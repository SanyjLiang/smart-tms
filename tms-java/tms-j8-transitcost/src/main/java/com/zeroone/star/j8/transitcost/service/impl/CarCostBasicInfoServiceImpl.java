package com.zeroone.star.j8.transitcost.service.impl;

import com.baomidou.mybatisplus.core.conditions.query.LambdaQueryWrapper;
import com.baomidou.mybatisplus.extension.plugins.pagination.Page;
import com.baomidou.mybatisplus.extension.service.impl.ServiceImpl;
import com.zeroone.star.j8.transitcost.bo.SalaryBO;
import com.zeroone.star.j8.transitcost.bo.WaybillCheckBO;
import com.zeroone.star.j8.transitcost.entity.CarCostBasicInfoDO;
import com.zeroone.star.j8.transitcost.exception.BusinessException;
import com.zeroone.star.j8.transitcost.mapper.CarCostBasicInfoMapper;
import com.zeroone.star.j8.transitcost.service.ICarCostBasicInfoService;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j8.transitcost.SalaryConfirmFlagDTO;
import com.zeroone.star.project.dto.j8.transitcost.SalaryDTO;
import com.zeroone.star.project.query.j8.transitcost.SalaryQuery;
import com.zeroone.star.project.vo.j8.transitcost.SalaryVO;
import jakarta.annotation.Resource;
import org.springframework.stereotype.Service;
import org.springframework.transaction.annotation.Transactional;
import org.springframework.util.CollectionUtils;
import org.springframework.util.StringUtils;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;

/**
 * <p>
 * 自有车-基本信息 服务实现类
 * </p>
 *
 * @author 七洛1037
 * @since 2026-11-23
 */
@Service
public class CarCostBasicInfoServiceImpl extends ServiceImpl<CarCostBasicInfoMapper, CarCostBasicInfoDO> implements ICarCostBasicInfoService {

    /**
     * 运单状态：已作废
     */
    private static final Integer WAYBILL_STATUS_VOIDED = 50;

    /**
     * 确认状态：已确认
     */
    private static final Integer CONFIRM_FLAG_CONFIRMED = 1;

    /**
     * 确认状态：未确认
     */
    private static final Integer CONFIRM_FLAG_UNCONFIRMED = 0;

    /**
     * 确认状态文案：已确认
     */
    private static final String CONFIRM_TEXT_YES = "已确认";

    /**
     * 确认状态文案：未确认
     */
    private static final String CONFIRM_TEXT_NO = "未确认";

    /**
     * 出勤天数上限
     */
    private static final int ATTENDANCE_DAYS_MAX = 31;

    @Resource
    MsSalaryMapper msSalaryMapper;

    @Override
    public PageDTO<SalaryVO> querySalaryPage(SalaryQuery query, Long enterpriseId) {
        // 构建分页对象
        Page<SalaryBO> page = new Page<>(query.getPageIndex(), query.getPageSize());
        // 执行条件分页查询（SQL 内含企业隔离与动态条件）
        Page<SalaryBO> resultPage = baseMapper.selectSalaryPage(page, query, enterpriseId);
        // 转换分页结果
        return PageDTO.create(resultPage, bo -> msSalaryMapper.salaryBoToSalaryVO(bo));
    }

    @Override
    @Transactional(rollbackFor = Exception.class)
    public String addSalary(SalaryBO salaryBO, Long enterpriseId) {
        // 校验填写字段边界
        validateSalaryFields(salaryBO);
        // 校验运单：存在、未作废、归属当前登录企业
        WaybillCheckBO waybill = requireValidWaybill(salaryBO.getWaybillNumber(), enterpriseId);
        // 每运单一条约束：已存在记录则拒绝
        CarCostBasicInfoDO existing = selectByWaybill(waybill.getWaybillId(), enterpriseId);
        if (existing != null) {
            // 已确认的记录不可覆盖（须先反确认）
            if (Objects.equals(existing.getConfirmFlag(), CONFIRM_FLAG_CONFIRMED)) {
                throw new BusinessException("信息已确认，不可修改");
            }
            throw new BusinessException("该运单已存在工资记录，请走修改");
        }
        // 服务端计算合计（从表单字段求和，不信任前端，规避参考系统空对象求和缺陷）
        salaryBO.setSalaryTotal(salaryBO.getCommissionSalary()
                .add(salaryBO.getBasicSalary())
                .add(salaryBO.getAllowance()));
        // 回填服务端字段
        salaryBO.setEnterpriseId(enterpriseId);
        salaryBO.setWaybillId(waybill.getWaybillId());
        salaryBO.setConfirmFlag(0);
        // 落库（主键由 ASSIGN_ID 应用侧生成，confirm_flag=0 未确认）
        if (!save(salaryBO)) {
            throw new BusinessException("工资信息保存失败");
        }
        return String.valueOf(salaryBO.getBasicInfoId());
    }

    @Override
    @Transactional(rollbackFor = Exception.class)
    public void modifySalary(SalaryBO salaryBO, Long enterpriseId) {
        // 运单号是修改的定位键，必填
        if (!StringUtils.hasText(salaryBO.getWaybillNumber())) {
            throw new BusinessException("运单号不能为空");
        }
        // 校验填写字段边界
        validateSalaryFields(salaryBO);
        // 校验运单：存在、未作废、归属当前登录企业（运单号即记录归属，运单不可改）
        WaybillCheckBO waybill = requireValidWaybill(salaryBO.getWaybillNumber(), enterpriseId);
        // 查询已有工资记录
        CarCostBasicInfoDO existing = selectByWaybill(waybill.getWaybillId(), enterpriseId);
        if (existing == null) {
            // 记录可能已被并发删除
            throw new BusinessException("工资记录不存在，请刷新列表");
        }
        // 已确认的记录不可修改（须先反确认）
        if (Objects.equals(existing.getConfirmFlag(), CONFIRM_FLAG_CONFIRMED)) {
            throw new BusinessException("信息已确认，不可修改");
        }
        // 服务端重算合计（以本次提交值为准）
        salaryBO.setSalaryTotal(salaryBO.getCommissionSalary()
                .add(salaryBO.getBasicSalary())
                .add(salaryBO.getAllowance()));
        // 回填定位与服务端字段
        salaryBO.setBasicInfoId(existing.getBasicInfoId());
        salaryBO.setEnterpriseId(enterpriseId);
        salaryBO.setWaybillId(waybill.getWaybillId());
        // 本接口不改确认状态：置空让更新跳过该列
        salaryBO.setConfirmFlag(null);
        // 落库
        if (!updateById(salaryBO)) {
            throw new BusinessException("工资信息修改失败");
        }
    }

    @Override
    @Transactional(rollbackFor = Exception.class)
    public void removeSalary(SalaryDTO salaryDTO, Long enterpriseId) {
        // 运单号是本接口的定位键，必填
        if (salaryDTO == null || !StringUtils.hasText(salaryDTO.getWaybillNumber())) {
            throw new BusinessException("运单号不能为空");
        }
        // 校验运单：存在、未作废、归属当前登录企业
        WaybillCheckBO waybill = requireValidWaybill(salaryDTO.getWaybillNumber(), enterpriseId);
        // 查询该运单的工资记录
        CarCostBasicInfoDO existing = selectByWaybill(waybill.getWaybillId(), enterpriseId);
        if (existing == null) {
            throw new BusinessException("该运单没有工资记录，无法删除");
        }
        // 已确认的工资不允许直接删除，必须先反确认
        if (Objects.equals(existing.getConfirmFlag(), CONFIRM_FLAG_CONFIRMED)) {
            throw new BusinessException("工资已确认，请先反确认后再删除");
        }
        // 物理删除（t_car_cost_basic_info 无逻辑删除标记）
        if (!removeById(existing.getBasicInfoId())) {
            throw new BusinessException("工资删除失败");
        }
    }

    @Override
    @Transactional(rollbackFor = Exception.class)
    public void modifySalaryConfirmFlag(SalaryConfirmFlagDTO dto, Long enterpriseId) {
        if (dto == null || CollectionUtils.isEmpty(dto.getWaybillNumbers())) {
            throw new BusinessException("运单号列表不能为空");
        }
        // 文案转状态位：已确认=1，未确认=0
        Integer targetFlag = CONFIRM_TEXT_YES.equals(dto.getConfirmFlag())
                ? CONFIRM_FLAG_CONFIRMED : CONFIRM_FLAG_UNCONFIRMED;
        // 运单号去重，避免同一条记录被重复处理
        List<String> waybillNumbers = dto.getWaybillNumbers().stream()
                .filter(StringUtils::hasText)
                .distinct()
                .toList();
        if (waybillNumbers.isEmpty()) {
            throw new BusinessException("运单号列表不能为空");
        }
        // 先全部核对：每个运单号都要有工资记录，避免"改了一半才发现缺失"
        List<CarCostBasicInfoDO> updates = new ArrayList<>(waybillNumbers.size());
        for (String waybillNumber : waybillNumbers) {
            WaybillCheckBO waybill = requireValidWaybill(waybillNumber, enterpriseId);
            CarCostBasicInfoDO existing = selectByWaybill(waybill.getWaybillId(), enterpriseId);
            if (existing == null) {
                throw new BusinessException("运单 " + waybillNumber + " 没有工资记录，请检查后重试");
            }
            CarCostBasicInfoDO update = new CarCostBasicInfoDO();
            update.setBasicInfoId(existing.getBasicInfoId());
            update.setConfirmFlag(targetFlag);
            updates.add(update);
        }
        // 一条 SQL 批量更新确认状态
        if (!updateBatchById(updates)) {
            throw new BusinessException("确认状态更新失败");
        }
    }

    /**
     * 按运单查询已有工资记录（每运单一条约束）
     * @param waybillId 运单id
     * @param enterpriseId 当前登录企业id
     * @return 工资记录；不存在返回 null
     */
    private CarCostBasicInfoDO selectByWaybill(Long waybillId, Long enterpriseId) {
        return baseMapper.selectOne(new LambdaQueryWrapper<CarCostBasicInfoDO>()
                .eq(CarCostBasicInfoDO::getWaybillId, waybillId)
                .eq(CarCostBasicInfoDO::getEnterpriseId, enterpriseId));
    }

    /**
     * 校验运单：存在、未作废且归属当前登录企业
     * @param waybillNumber 运单号
     * @param enterpriseId 当前登录企业id
     * @return 运单校验信息
     */
    private WaybillCheckBO requireValidWaybill(String waybillNumber, Long enterpriseId) {
        // 按运单号查询运单校验信息
        WaybillCheckBO waybill = baseMapper.selectWaybillForCheck(waybillNumber);
        // 运单不存在或已作废
        if (waybill == null || Objects.equals(waybill.getWaybillStatus(), WAYBILL_STATUS_VOIDED)) {
            throw new BusinessException("运单不存在或已作废");
        }
        // 运单企业与当前登录企业不一致
        if (!Objects.equals(waybill.getEnterpriseId(), enterpriseId)) {
            throw new BusinessException("运单所属企业和当前登录企业不一致");
        }
        return waybill;
    }

    /**
     * 校验工资填写字段边界（数值范围由服务端兜底，不依赖前端校验）
     * @param salaryBO 工资业务对象
     */
    private void validateSalaryFields(SalaryBO salaryBO) {
        // 三项里程与用油量：必填且不为负
        if (salaryBO.getHighSpeedMileage() == null || salaryBO.getLowSpeedMileage() == null
                || salaryBO.getGpsMileage() == null || salaryBO.getOilConsumption() == null) {
            throw new BusinessException("里程与用油量不能为空");
        }
        if (isNegative(salaryBO.getHighSpeedMileage()) || isNegative(salaryBO.getLowSpeedMileage())
                || isNegative(salaryBO.getGpsMileage()) || isNegative(salaryBO.getOilConsumption())) {
            throw new BusinessException("里程与用油量不能为负数");
        }
        // 出勤天数：必填且在 0~31 之间
        if (salaryBO.getAttendanceDays() == null) {
            throw new BusinessException("出勤天数不能为空");
        }
        if (salaryBO.getAttendanceDays() < 0 || salaryBO.getAttendanceDays() > ATTENDANCE_DAYS_MAX) {
            throw new BusinessException("出勤天数必须在0~31之间");
        }
        // 三项工资：必填且不为负
        if (salaryBO.getCommissionSalary() == null || salaryBO.getBasicSalary() == null
                || salaryBO.getAllowance() == null) {
            throw new BusinessException("各项工资不能为空");
        }
        if (isNegative(salaryBO.getCommissionSalary()) || isNegative(salaryBO.getBasicSalary())
                || isNegative(salaryBO.getAllowance())) {
            throw new BusinessException("各项工资不能为负数");
        }
    }

    /**
     * 判断数值是否为负数
     * @param value 数值
     * @return 是否为负数
     */
    private boolean isNegative(BigDecimal value) {
        return value.compareTo(BigDecimal.ZERO) < 0;
    }
}
