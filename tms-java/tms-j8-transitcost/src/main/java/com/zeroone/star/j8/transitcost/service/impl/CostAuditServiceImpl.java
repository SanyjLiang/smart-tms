package com.zeroone.star.j8.transitcost.service.impl;

import com.baomidou.mybatisplus.core.conditions.update.LambdaUpdateWrapper;
import com.baomidou.mybatisplus.extension.plugins.pagination.Page;
import com.zeroone.star.j8.transitcost.entity.CarCostCashPay;
import com.zeroone.star.j8.transitcost.entity.CarCostCashReceive;
import com.zeroone.star.j8.transitcost.entity.CarCostCategory;
import com.zeroone.star.j8.transitcost.entity.CarCostEtcPay;
import com.zeroone.star.j8.transitcost.entity.CarCostOilCardReceive;
import com.zeroone.star.j8.transitcost.entity.CarCostOilPay;
import com.zeroone.star.j8.transitcost.entity.CarCostTabulation;
import com.zeroone.star.j8.transitcost.entity.CarCostUreaPay;
import com.zeroone.star.j8.transitcost.entity.Employee;
import com.zeroone.star.j8.transitcost.entity.TWaybill;
import com.zeroone.star.j8.transitcost.mapper.CarCostCashPayMapper;
import com.zeroone.star.j8.transitcost.mapper.CarCostCashReceiveMapper;
import com.zeroone.star.j8.transitcost.mapper.CarCostCategoryMapper;
import com.zeroone.star.j8.transitcost.mapper.CarCostEtcPayMapper;
import com.zeroone.star.j8.transitcost.mapper.CarCostOilCardReceiveMapper;
import com.zeroone.star.j8.transitcost.mapper.CarCostOilPayMapper;
import com.zeroone.star.j8.transitcost.mapper.CarCostTabulationMapper;
import com.zeroone.star.j8.transitcost.mapper.CarCostUreaPayMapper;
import com.zeroone.star.j8.transitcost.mapper.EmployeeMapper;
import com.zeroone.star.j8.transitcost.mapper.TWaybillMapper;
import com.zeroone.star.j8.transitcost.service.CostAuditService;
import com.zeroone.star.project.components.user.UserDTO;
import com.zeroone.star.project.components.user.UserHolder;
import com.zeroone.star.project.dto.FileDTO;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j8.transitcost.CostAuditApproveDTO;
import com.zeroone.star.project.dto.j8.transitcost.CostAuditDTO;
import com.zeroone.star.project.dto.j8.transitcost.CostRelateWaybillDTO;
import com.zeroone.star.project.query.j8.transitcost.CostAuditQuery;
import com.zeroone.star.project.vo.j8.transitcost.CostAuditVO;
import lombok.RequiredArgsConstructor;
import org.springframework.stereotype.Service;
import org.springframework.transaction.annotation.Transactional;
import org.springframework.util.StringUtils;

import java.time.LocalDateTime;
import java.time.format.DateTimeFormatter;
import java.util.List;
import java.util.Objects;

/**
 * <p>
 * 费用审核 业务实现
 * </p>
 * 六类费用单据：1现金申请 2油卡充值 3现金支出 4油费支出 5ETC支出 6尿素支出
 * <p>
 * 每新增一条费用 = 明细表一条 + 汇总表一条，汇总表通过 module_id 指向明细主键
 *
 * @author changmeng
 * @since 2026-11-24
 */
@Service
@RequiredArgsConstructor
public class CostAuditServiceImpl implements CostAuditService {

    /**
     * 审核状态：1 待审核
     */
    private static final byte AUDIT_STATUS_PENDING = 1;

    /**
     * 审核状态：2 已通过
     */
    private static final byte AUDIT_STATUS_APPROVED = 2;

    /**
     * 审核状态：3 已驳回
     */
    private static final byte AUDIT_STATUS_REJECTED = 3;

    /**
     * 批量操作单次上限（与入参注释保持一致）
     */
    private static final int MAX_BATCH_OPERATE = 15;

    private static final DateTimeFormatter TIME_FORMATTER = DateTimeFormatter.ofPattern("yyyy-MM-dd HH:mm:ss");

    /**
     * 创建人类型默认值：1 表示管理端（员工）
     */
    private static final int DEFAULT_CREATE_USER_TYPE = 1;

    /**
     * 创建人类型描述默认值
     */
    private static final String DEFAULT_CREATE_USER_TYPE_DESC = "员工";

    private final CarCostTabulationMapper tabulationMapper;
    private final CarCostCashReceiveMapper cashReceiveMapper;
    private final CarCostOilCardReceiveMapper oilCardReceiveMapper;
    private final CarCostCashPayMapper cashPayMapper;
    private final CarCostOilPayMapper oilPayMapper;
    private final CarCostEtcPayMapper etcPayMapper;
    private final CarCostUreaPayMapper ureaPayMapper;
    private final CarCostCategoryMapper categoryMapper;
    private final EmployeeMapper employeeMapper;
    private final TWaybillMapper waybillMapper;
    private final UserHolder userHolder;

    @Override
    public PageDTO<CostAuditVO> queryPage(CostAuditQuery query) {
        Long enterpriseId = requireUser().getEnterpriseId();
        // MyBatis-Plus 分页插件会把查询结果回填到 page 对象
        Page<CostAuditVO> page = new Page<>(query.getPageIndex(), query.getPageSize());
        tabulationMapper.selectAuditPage(page, query, enterpriseId);
        return PageDTO.create(page);
    }

    @Override
    @Transactional(rollbackFor = Exception.class)
    public void approve(CostAuditApproveDTO dto) {
        Long enterpriseId = requireUser().getEnterpriseId();
        List<Long> ids = distinctIds(dto.getIds(), "请选择要审核的费用记录");
        Integer result = dto.getResult();
        if (result == null || (result != AUDIT_STATUS_APPROVED && result != AUDIT_STATUS_REJECTED)) {
            throw new IllegalArgumentException("审核结论只能为 2（通过）或 3（驳回）");
        }
        if (result == AUDIT_STATUS_REJECTED && !StringUtils.hasText(dto.getReason())) {
            throw new IllegalArgumentException("驳回时必须填写驳回原因");
        }
        List<CarCostTabulation> tabulations = loadTabulations(ids, enterpriseId);
        // 只允许待审核的记录被审核，防止重复审核覆盖已有结论
        for (CarCostTabulation tabulation : tabulations) {
            if (!Objects.equals(tabulation.getAuditStatus(), AUDIT_STATUS_PENDING)) {
                throw new IllegalArgumentException("只有待审核的费用可以审核，请刷新后重试");
            }
        }
        // 通过时清空驳回原因，驳回时写入原因
        LambdaUpdateWrapper<CarCostTabulation> update = new LambdaUpdateWrapper<>();
        update.in(CarCostTabulation::getTabulationId, ids)
                .set(CarCostTabulation::getAuditStatus, result.byteValue())
                .set(CarCostTabulation::getAuditRemark,
                        result == AUDIT_STATUS_REJECTED ? dto.getReason() : null);
        if (tabulationMapper.update(null, update) <= 0) {
            throw new IllegalArgumentException("审核失败，请重试");
        }
    }

    @Override
    @Transactional(rollbackFor = Exception.class)
    public void relateWaybill(CostRelateWaybillDTO dto) {
        Long enterpriseId = requireUser().getEnterpriseId();
        List<Long> ids = distinctIds(dto.getCostIds(), "请选择要关联的费用记录");
        Long waybillId = dto.getWaybillId();
        if (waybillId == null) {
            throw new IllegalArgumentException("运单不能为空");
        }
        List<CarCostTabulation> tabulations = loadTabulations(ids, enterpriseId);
        // 运单必须存在且属于当前企业
        TWaybill waybill = waybillMapper.selectById(waybillId);
        if (waybill == null) {
            throw new IllegalArgumentException("运单不存在");
        }
        if (!Objects.equals(waybill.getEnterpriseId(), enterpriseId)) {
            throw new IllegalArgumentException("运单所属企业和当前登录企业不一致");
        }
        for (CarCostTabulation tabulation : tabulations) {
            // 已有运单的直接报错，不做覆盖（避免串单）
            if (tabulation.getWaybillId() != null) {
                throw new IllegalArgumentException("费用已关联运单，不能重复关联");
            }
            // 审核驳回的费用不进入核算，不允许关联运单
            if (Objects.equals(tabulation.getAuditStatus(), AUDIT_STATUS_REJECTED)) {
                throw new IllegalArgumentException("审核驳回的费用不能关联运单");
            }
        }
        LambdaUpdateWrapper<CarCostTabulation> update = new LambdaUpdateWrapper<>();
        update.in(CarCostTabulation::getTabulationId, ids)
                .set(CarCostTabulation::getWaybillId, waybillId);
        if (tabulationMapper.update(null, update) <= 0) {
            throw new IllegalArgumentException("关联运单失败，请重试");
        }
    }

    @Override
    @Transactional(rollbackFor = Exception.class)
    public void cancelWaybill(CostRelateWaybillDTO dto) {
        Long enterpriseId = requireUser().getEnterpriseId();
        List<Long> ids = distinctIds(dto.getCostIds(), "请选择要取消关联的费用记录");
        Long waybillId = dto.getWaybillId();
        if (waybillId == null) {
            throw new IllegalArgumentException("运单不能为空");
        }
        List<CarCostTabulation> tabulations = loadTabulations(ids, enterpriseId);
        for (CarCostTabulation tabulation : tabulations) {
            if (tabulation.getWaybillId() == null) {
                throw new IllegalArgumentException("费用未关联运单，无需取消关联");
            }
            // 传入运单必须与当前关联一致，防止误取消别的运单
            if (!Objects.equals(tabulation.getWaybillId(), waybillId)) {
                throw new IllegalArgumentException("费用关联的运单与传入运单不一致");
            }
            // 审核通过的费用已进入核算，不允许再改动运单关联
            if (Objects.equals(tabulation.getAuditStatus(), AUDIT_STATUS_APPROVED)) {
                throw new IllegalArgumentException("审核通过的费用不能取消关联");
            }
        }
        LambdaUpdateWrapper<CarCostTabulation> update = new LambdaUpdateWrapper<>();
        update.in(CarCostTabulation::getTabulationId, ids)
                .set(CarCostTabulation::getWaybillId, null);
        if (tabulationMapper.update(null, update) <= 0) {
            throw new IllegalArgumentException("取消关联失败，请重试");
        }
    }

    /**
     * 入参 ID 列表去重与边界校验
     *
     * @param ids          入参 ID 列表
     * @param emptyMessage 列表为空时的提示
     * @return 去重后的 ID 列表
     */
    private List<Long> distinctIds(List<Long> ids, String emptyMessage) {
        if (ids == null || ids.isEmpty()) {
            throw new IllegalArgumentException(emptyMessage);
        }
        List<Long> distinct = ids.stream().filter(Objects::nonNull).distinct().toList();
        if (distinct.isEmpty()) {
            throw new IllegalArgumentException(emptyMessage);
        }
        if (distinct.size() > MAX_BATCH_OPERATE) {
            throw new IllegalArgumentException("一次最多操作" + MAX_BATCH_OPERATE + "条");
        }
        return distinct;
    }

    /**
     * 按 ID 加载费用汇总记录，并校验存在性与企业归属
     *
     * @param ids          费用汇总表 ID 列表
     * @param enterpriseId 当前登录企业 ID
     * @return 费用汇总记录
     */
    private List<CarCostTabulation> loadTabulations(List<Long> ids, Long enterpriseId) {
        List<CarCostTabulation> tabulations = tabulationMapper.selectBatchIds(ids);
        if (tabulations.size() != ids.size()) {
            throw new IllegalArgumentException("部分费用记录不存在，请刷新后重试");
        }
        for (CarCostTabulation tabulation : tabulations) {
            if (!Objects.equals(tabulation.getEnterpriseId(), enterpriseId)) {
                throw new IllegalArgumentException("存在不属于当前企业的费用记录");
            }
        }
        return tabulations;
    }

    @Override
    @Transactional(rollbackFor = Exception.class)
    public Long add(CostAuditDTO dto) {
        int moduleType = requireModuleType(dto.getModuleType());
        if (dto.getAmount() == null) {
            throw new IllegalArgumentException("金额不能为空");
        }
        if (dto.getAmount().compareTo(java.math.BigDecimal.ZERO) <= 0) {
            throw new IllegalArgumentException("金额必须大于 0");
        }
        UserDTO user = requireUser();
        LocalDateTime createTime = parseTime(dto.getCreateTime());
        CarCostCategory category = resolveCategory(dto.getCategoryId(), moduleType);

        Long moduleId;
        switch (moduleType) {
            case 1 -> {
                CarCostCashReceive entity = new CarCostCashReceive();
                fillCommon(entity, dto, user, createTime);
                cashReceiveMapper.insert(entity);
                moduleId = entity.getCashReceiveId();
            }
            case 2 -> {
                if (dto.getOilCardId() == null) {
                    throw new IllegalArgumentException("油卡充值必须选择油卡");
                }
                CarCostOilCardReceive entity = new CarCostOilCardReceive();
                fillCommon(entity, dto, user, createTime);
                entity.setOilCardId(dto.getOilCardId());
                oilCardReceiveMapper.insert(entity);
                moduleId = entity.getOilCardReceiveId();
            }
            case 3 -> {
                CarCostCashPay entity = new CarCostCashPay();
                fillCommon(entity, dto, user, createTime);
                fillCategory(entity, category, dto.getCategoryId());
                cashPayMapper.insert(entity);
                moduleId = entity.getCashPayId();
            }
            case 4 -> {
                if (dto.getOilConsumption() == null
                        || dto.getOilConsumption().compareTo(java.math.BigDecimal.ZERO) <= 0) {
                    throw new IllegalArgumentException("加油升数必须大于 0");
                }
                CarCostOilPay entity = new CarCostOilPay();
                fillCommon(entity, dto, user, createTime);
                fillCategory(entity, category, dto.getCategoryId());
                entity.setOilCardId(dto.getOilCardId());
                entity.setFuelType(dto.getFuelType());
                entity.setOilConsumption(dto.getOilConsumption());
                oilPayMapper.insert(entity);
                moduleId = entity.getOilPayId();
            }
            case 5 -> {
                CarCostEtcPay entity = new CarCostEtcPay();
                fillCommon(entity, dto, user, createTime);
                fillCategory(entity, category, dto.getCategoryId());
                etcPayMapper.insert(entity);
                moduleId = entity.getEtcPayId();
            }
            case 6 -> {
                CarCostUreaPay entity = new CarCostUreaPay();
                fillCommon(entity, dto, user, createTime);
                fillCategory(entity, category, dto.getCategoryId());
                entity.setOilCardId(dto.getOilCardId());
                ureaPayMapper.insert(entity);
                moduleId = entity.getUreaPayId();
            }
            default -> throw new IllegalArgumentException("模块类型不合法");
        }

        CarCostTabulation tabulation = new CarCostTabulation();
        tabulation.setModuleId(moduleId);
        tabulation.setModuleType((byte) moduleType);
        tabulation.setAmount(dto.getAmount());
        tabulation.setAuditStatus(AUDIT_STATUS_PENDING);
        tabulation.setEnterpriseId(user.getEnterpriseId());
        tabulation.setWaybillId(dto.getWaybillId());
        tabulation.setDriverId(dto.getDriverId());
        tabulation.setVehicleId(dto.getVehicleId());
        tabulation.setCategoryId(dto.getCategoryId());
        tabulation.setOilCardId(dto.getOilCardId());
        tabulation.setCreateUserType(toByte(user.getUserType()));
        tabulation.setCreateUserTypeDesc(user.getUserTypeDesc());
        tabulation.setCreateTime(createTime);
        tabulationMapper.insert(tabulation);


        return tabulation.getTabulationId();
    }

    @Override
    @Transactional(rollbackFor = Exception.class)
    public void modify(CostAuditDTO dto) {
        if (dto.getTabulationId() == null) {
            throw new IllegalArgumentException("费用列表ID不能为空");
        }
        CarCostTabulation tabulation = tabulationMapper.selectById(dto.getTabulationId());
        if (tabulation == null) {
            throw new IllegalArgumentException("费用记录不存在");
        }
        // 企业隔离：只能修改本企业记录
        UserDTO user = requireUser();
        if (!user.getEnterpriseId().equals(tabulation.getEnterpriseId())) {
            throw new IllegalArgumentException("无权操作其他企业的费用记录");
        }
        if (tabulation.getAuditStatus() == null || tabulation.getAuditStatus() != AUDIT_STATUS_PENDING) {
            throw new IllegalArgumentException("仅待审核状态的费用可以修改");
        }
        if (dto.getAmount() == null) {
            throw new IllegalArgumentException("金额不能为空");
        }
        if (dto.getAmount().compareTo(java.math.BigDecimal.ZERO) <= 0) {
            throw new IllegalArgumentException("金额必须大于 0");
        }

        // 单据类型以库中记录为准，避免前端篡改后写错明细表
        Byte rawMt = tabulation.getModuleType();
        if (rawMt == null) {
            throw new IllegalArgumentException("模块类型不合法");
        }
        int moduleType = requireModuleType((int) rawMt);
        CarCostCategory category = resolveCategory(dto.getCategoryId(), moduleType);
        Long moduleId = tabulation.getModuleId();

        switch (moduleType) {
            case 1 -> {
                CarCostCashReceive entity = new CarCostCashReceive();
                entity.setCashReceiveId(moduleId);
                fillUpdateCommon(entity, dto);
                cashReceiveMapper.updateById(entity);
            }
            case 2 -> {
                if (dto.getOilCardId() == null) {
                    throw new IllegalArgumentException("油卡充值必须选择油卡");
                }
                CarCostOilCardReceive entity = new CarCostOilCardReceive();
                entity.setOilCardReceiveId(moduleId);
                fillUpdateCommon(entity, dto);
                entity.setOilCardId(dto.getOilCardId());
                oilCardReceiveMapper.updateById(entity);
            }
            case 3 -> {
                CarCostCashPay entity = new CarCostCashPay();
                entity.setCashPayId(moduleId);
                fillUpdateCommon(entity, dto);
                if (category != null) {
                    entity.setCategoryId(dto.getCategoryId());
                    entity.setCostType(category.getCostType());
                    entity.setCategoryName(category.getCategoryName());
                    entity.setPayMode(category.getPayMode());
                }
                cashPayMapper.updateById(entity);
            }
            case 4 -> {
                if (dto.getOilConsumption() == null
                        || dto.getOilConsumption().compareTo(java.math.BigDecimal.ZERO) <= 0) {
                    throw new IllegalArgumentException("加油升数必须大于 0");
                }
                CarCostOilPay entity = new CarCostOilPay();
                entity.setOilPayId(moduleId);
                fillUpdateCommon(entity, dto);
                entity.setOilCardId(dto.getOilCardId());
                entity.setFuelType(dto.getFuelType());
                entity.setOilConsumption(dto.getOilConsumption());
                if (category != null) {
                    entity.setCategoryId(dto.getCategoryId());
                    entity.setCostType(category.getCostType());
                    entity.setCategoryName(category.getCategoryName());
                    entity.setPayMode(category.getPayMode());
                }
                oilPayMapper.updateById(entity);
            }
            case 5 -> {
                CarCostEtcPay entity = new CarCostEtcPay();
                entity.setEtcPayId(moduleId);
                fillUpdateCommon(entity, dto);
                if (category != null) {
                    entity.setCategoryId(dto.getCategoryId());
                    entity.setCostType(category.getCostType());
                    entity.setCategoryName(category.getCategoryName());
                    entity.setPayMode(category.getPayMode());
                }
                etcPayMapper.updateById(entity);
            }
            case 6 -> {
                CarCostUreaPay entity = new CarCostUreaPay();
                entity.setUreaPayId(moduleId);
                fillUpdateCommon(entity, dto);
                entity.setOilCardId(dto.getOilCardId());
                if (category != null) {
                    entity.setCategoryId(dto.getCategoryId());
                    entity.setCostType(category.getCostType());
                    entity.setCategoryName(category.getCategoryName());
                    entity.setPayMode(category.getPayMode());
                }
                ureaPayMapper.updateById(entity);
            }
            default -> throw new IllegalArgumentException("模块类型不合法");
        }

        CarCostTabulation update = new CarCostTabulation();
        update.setTabulationId(tabulation.getTabulationId());
        update.setAmount(dto.getAmount());
        update.setWaybillId(dto.getWaybillId());
        update.setDriverId(dto.getDriverId());
        update.setVehicleId(dto.getVehicleId());
        update.setCategoryId(dto.getCategoryId());
        update.setOilCardId(dto.getOilCardId());
        tabulationMapper.updateById(update);
    }

    @Override
    @Transactional(rollbackFor = Exception.class)
    public void remove(Long tabulationId) {
        if (tabulationId == null) {
            throw new IllegalArgumentException("费用列表ID不能为空");
        }
        CarCostTabulation tabulation = tabulationMapper.selectById(tabulationId);
        if (tabulation == null) {
            throw new IllegalArgumentException("费用记录不存在");
        }
        // 企业隔离：只能删除本企业记录
        UserDTO user = requireUser();
        if (!user.getEnterpriseId().equals(tabulation.getEnterpriseId())) {
            throw new IllegalArgumentException("无权操作其他企业的费用记录");
        }
        if (tabulation.getAuditStatus() != null && tabulation.getAuditStatus() == AUDIT_STATUS_APPROVED) {
            throw new IllegalArgumentException("已审核通过的费用请先驳回再删除");
        }
        // TODO 运单工资已确认时禁止删除；已审核通过需回退现金/油卡余额（待工资确认与余额表逻辑接入后补充）

        Byte rawMt = tabulation.getModuleType();
        if (rawMt == null) {
            throw new IllegalArgumentException("模块类型不合法");
        }
        int moduleType = requireModuleType((int) rawMt);
        Long moduleId = tabulation.getModuleId();
        switch (moduleType) {
            case 1 -> cashReceiveMapper.deleteById(moduleId);
            case 2 -> oilCardReceiveMapper.deleteById(moduleId);
            case 3 -> cashPayMapper.deleteById(moduleId);
            case 4 -> oilPayMapper.deleteById(moduleId);
            case 5 -> etcPayMapper.deleteById(moduleId);
            case 6 -> ureaPayMapper.deleteById(moduleId);
            default -> throw new IllegalArgumentException("模块类型不合法");
        }
        tabulationMapper.deleteById(tabulationId);
    }

    /**
     * 明细表公共字段：企业、运单、司机、车辆、金额、附件、备注、审核状态、创建人
     */
    private void fillCommon(CarCostCashReceive entity, CostAuditDTO dto, UserDTO user, LocalDateTime createTime) {
        entity.setEnterpriseId(user.getEnterpriseId());
        entity.setWaybillId(dto.getWaybillId());
        entity.setDriverId(dto.getDriverId());
        entity.setVehicleId(dto.getVehicleId());
        entity.setAmount(dto.getAmount());
        entity.setAttachment(FileDTO.firstUrl(dto.getAttachment()));
        entity.setRemark(dto.getRemark());
        entity.setAuditStatus(AUDIT_STATUS_PENDING);
        entity.setCreateUserId(parseUserId(user));
        entity.setCreateUserName(user.getUsername());
        entity.setCreateUserType(toByte(user.getUserType()));
        entity.setCreateUserTypeDesc(user.getUserTypeDesc());
        entity.setCreateTime(createTime);
    }

    private void fillCommon(CarCostOilCardReceive entity, CostAuditDTO dto, UserDTO user, LocalDateTime createTime) {
        entity.setEnterpriseId(user.getEnterpriseId());
        entity.setWaybillId(dto.getWaybillId());
        entity.setDriverId(dto.getDriverId());
        entity.setVehicleId(dto.getVehicleId());
        entity.setAmount(dto.getAmount());
        entity.setAttachment(FileDTO.firstUrl(dto.getAttachment()));
        entity.setRemark(dto.getRemark());
        entity.setAuditStatus(AUDIT_STATUS_PENDING);
        entity.setCreateUserId(parseUserId(user));
        entity.setCreateUserName(user.getUsername());
        entity.setCreateUserType(toByte(user.getUserType()));
        entity.setCreateUserTypeDesc(user.getUserTypeDesc());
        entity.setCreateTime(createTime);
    }

    private void fillCommon(CarCostCashPay entity, CostAuditDTO dto, UserDTO user, LocalDateTime createTime) {
        entity.setEnterpriseId(user.getEnterpriseId());
        entity.setWaybillId(dto.getWaybillId());
        entity.setDriverId(dto.getDriverId());
        entity.setVehicleId(dto.getVehicleId());
        entity.setAmount(dto.getAmount());
        entity.setAttachment(FileDTO.firstUrl(dto.getAttachment()));
        entity.setRemark(dto.getRemark());
        entity.setAuditStatus(AUDIT_STATUS_PENDING);
        entity.setCreateUserId(parseUserId(user));
        entity.setCreateUserName(user.getUsername());
        entity.setCreateUserType(toByte(user.getUserType()));
        entity.setCreateUserTypeDesc(user.getUserTypeDesc());
        entity.setCreateTime(createTime);
    }

    private void fillCommon(CarCostOilPay entity, CostAuditDTO dto, UserDTO user, LocalDateTime createTime) {
        entity.setEnterpriseId(user.getEnterpriseId());
        entity.setWaybillId(dto.getWaybillId());
        entity.setDriverId(dto.getDriverId());
        entity.setVehicleId(dto.getVehicleId());
        entity.setAmount(dto.getAmount());
        entity.setAttachment(FileDTO.firstUrl(dto.getAttachment()));
        entity.setRemark(dto.getRemark());
        entity.setAuditStatus(AUDIT_STATUS_PENDING);
        entity.setCreateUserId(parseUserId(user));
        entity.setCreateUserName(user.getUsername());
        entity.setCreateUserType(toByte(user.getUserType()));
        entity.setCreateUserTypeDesc(user.getUserTypeDesc());
        entity.setCreateTime(createTime);
    }

    private void fillCommon(CarCostEtcPay entity, CostAuditDTO dto, UserDTO user, LocalDateTime createTime) {
        entity.setEnterpriseId(user.getEnterpriseId());
        entity.setWaybillId(dto.getWaybillId());
        entity.setDriverId(dto.getDriverId());
        entity.setVehicleId(dto.getVehicleId());
        entity.setAmount(dto.getAmount());
        entity.setAttachment(FileDTO.firstUrl(dto.getAttachment()));
        entity.setRemark(dto.getRemark());
        entity.setAuditStatus(AUDIT_STATUS_PENDING);
        entity.setCreateUserId(parseUserId(user));
        entity.setCreateUserName(user.getUsername());
        entity.setCreateUserType(toByte(user.getUserType()));
        entity.setCreateUserTypeDesc(user.getUserTypeDesc());
        entity.setCreateTime(createTime);
    }

    private void fillCommon(CarCostUreaPay entity, CostAuditDTO dto, UserDTO user, LocalDateTime createTime) {
        entity.setEnterpriseId(user.getEnterpriseId());
        entity.setWaybillId(dto.getWaybillId());
        entity.setDriverId(dto.getDriverId());
        entity.setVehicleId(dto.getVehicleId());
        entity.setAmount(dto.getAmount());
        entity.setAttachment(FileDTO.firstUrl(dto.getAttachment()));
        entity.setRemark(dto.getRemark());
        entity.setAuditStatus(AUDIT_STATUS_PENDING);
        entity.setCreateUserId(parseUserId(user));
        entity.setCreateUserName(user.getUsername());
        entity.setCreateUserType(toByte(user.getUserType()));
        entity.setCreateUserTypeDesc(user.getUserTypeDesc());
        entity.setCreateTime(createTime);
    }

    /**
     * 修改时的公共字段（只赋非空值，MyBatis-Plus 默认忽略 null）
     */
    private void fillUpdateCommon(CarCostCashReceive entity, CostAuditDTO dto) {
        entity.setWaybillId(dto.getWaybillId());
        entity.setDriverId(dto.getDriverId());
        entity.setVehicleId(dto.getVehicleId());
        entity.setAmount(dto.getAmount());
        entity.setAttachment(FileDTO.firstUrl(dto.getAttachment()));
        entity.setRemark(dto.getRemark());
    }

    private void fillUpdateCommon(CarCostOilCardReceive entity, CostAuditDTO dto) {
        entity.setWaybillId(dto.getWaybillId());
        entity.setDriverId(dto.getDriverId());
        entity.setVehicleId(dto.getVehicleId());
        entity.setAmount(dto.getAmount());
        entity.setAttachment(FileDTO.firstUrl(dto.getAttachment()));
        entity.setRemark(dto.getRemark());
    }

    private void fillUpdateCommon(CarCostCashPay entity, CostAuditDTO dto) {
        entity.setWaybillId(dto.getWaybillId());
        entity.setDriverId(dto.getDriverId());
        entity.setVehicleId(dto.getVehicleId());
        entity.setAmount(dto.getAmount());
        entity.setAttachment(FileDTO.firstUrl(dto.getAttachment()));
        entity.setRemark(dto.getRemark());
    }

    private void fillUpdateCommon(CarCostOilPay entity, CostAuditDTO dto) {
        entity.setWaybillId(dto.getWaybillId());
        entity.setDriverId(dto.getDriverId());
        entity.setVehicleId(dto.getVehicleId());
        entity.setAmount(dto.getAmount());
        entity.setAttachment(FileDTO.firstUrl(dto.getAttachment()));
        entity.setRemark(dto.getRemark());
    }

    private void fillUpdateCommon(CarCostEtcPay entity, CostAuditDTO dto) {
        entity.setWaybillId(dto.getWaybillId());
        entity.setDriverId(dto.getDriverId());
        entity.setVehicleId(dto.getVehicleId());
        entity.setAmount(dto.getAmount());
        entity.setAttachment(FileDTO.firstUrl(dto.getAttachment()));
        entity.setRemark(dto.getRemark());
    }

    private void fillUpdateCommon(CarCostUreaPay entity, CostAuditDTO dto) {
        entity.setWaybillId(dto.getWaybillId());
        entity.setDriverId(dto.getDriverId());
        entity.setVehicleId(dto.getVehicleId());
        entity.setAmount(dto.getAmount());
        entity.setAttachment(FileDTO.firstUrl(dto.getAttachment()));
        entity.setRemark(dto.getRemark());
    }

    /**
     * 写入从费用科目带出的三个字段
     */
    private void fillCategory(CarCostCashPay entity, CarCostCategory category, Long categoryId) {
        entity.setCategoryId(categoryId);
        entity.setCostType(category.getCostType());
        entity.setCategoryName(category.getCategoryName());
        entity.setPayMode(category.getPayMode());
    }

    private void fillCategory(CarCostOilPay entity, CarCostCategory category, Long categoryId) {
        entity.setCategoryId(categoryId);
        entity.setCostType(category.getCostType());
        entity.setCategoryName(category.getCategoryName());
        entity.setPayMode(category.getPayMode());
    }

    private void fillCategory(CarCostEtcPay entity, CarCostCategory category, Long categoryId) {
        entity.setCategoryId(categoryId);
        entity.setCostType(category.getCostType());
        entity.setCategoryName(category.getCategoryName());
        entity.setPayMode(category.getPayMode());
    }

    private void fillCategory(CarCostUreaPay entity, CarCostCategory category, Long categoryId) {
        entity.setCategoryId(categoryId);
        entity.setCostType(category.getCostType());
        entity.setCategoryName(category.getCategoryName());
        entity.setPayMode(category.getPayMode());
    }

    /**
     * moduleType：1现金申请 2油卡充值 这两类没有费用科目，不需要 categoryId
     */
    private CarCostCategory resolveCategory(Long categoryId, int moduleType) {
        if (moduleType == 1 || moduleType == 2) {
            return null;
        }
        if (categoryId == null) {
            throw new IllegalArgumentException("费用项不能为空");
        }
        CarCostCategory category = categoryMapper.selectById(categoryId);
        if (category == null) {
            throw new IllegalArgumentException("费用项不存在");
        }
        return category;
    }

    private int requireModuleType(Integer moduleType) {
        if (moduleType == null || moduleType < 1 || moduleType > 6) {
            throw new IllegalArgumentException("模块类型不合法，只能为 1~6");
        }
        return moduleType;
    }

    private UserDTO requireUser() {
        UserDTO user = userHolder.getCurrentUser();
        if (user == null) {
            throw new IllegalStateException("未获取到登录用户信息，请重新登录");
        }
        // 当前登录链路签发凭证时只写入了 id/sub/roles，没有 enterpriseId 与创建人类型，
        // 这里按登录名从 t_employee 反查补齐；正式登录链路把 enterpriseId 写进凭证后，本段可直接删除。
        if (user.getEnterpriseId() == null) {
            Employee employee = employeeMapper.selectByLoginName(user.getUsername());
            if (employee != null) {
                user.setEnterpriseId(employee.getEnterpriseId());
                if (employee.getEmployeeId() != null) {
                    user.setId(String.valueOf(employee.getEmployeeId()));
                }
            }
        }
        if (user.getEnterpriseId() == null) {
            throw new IllegalStateException("未获取到用户所属企业，请确认登录账号已绑定员工");
        }
        if (user.getUserType() == null) {
            user.setUserType(DEFAULT_CREATE_USER_TYPE);
        }
        if (user.getUserTypeDesc() == null) {
            user.setUserTypeDesc(DEFAULT_CREATE_USER_TYPE_DESC);
        }
        return user;
    }

    private Long parseUserId(UserDTO user) {
        if (user.getId() == null) {
            return null;
        }
        try {
            return Long.valueOf(user.getId());
        } catch (NumberFormatException e) {
            return null;
        }
    }

    private Byte toByte(Integer value) {
        return value == null ? null : value.byteValue();
    }

    /**
     * 费用日期：前端传 "yyyy-MM-dd HH:mm:ss"，不传则取当前时间
     */
    private LocalDateTime parseTime(String time) {
        if (time == null || time.isBlank()) {
            return LocalDateTime.now();
        }
        try {
            return LocalDateTime.parse(time, TIME_FORMATTER);
        } catch (Exception e) {
            throw new IllegalArgumentException("费用日期格式不正确，应为 yyyy-MM-dd HH:mm:ss");
        }
    }
}
