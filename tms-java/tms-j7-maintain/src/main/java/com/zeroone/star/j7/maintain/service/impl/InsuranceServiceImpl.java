package com.zeroone.star.j7.maintain.service.impl;

import cn.hutool.core.convert.Convert;
import com.baomidou.mybatisplus.core.conditions.update.LambdaUpdateWrapper;
import com.baomidou.mybatisplus.extension.plugins.pagination.Page;
import com.baomidou.mybatisplus.extension.service.impl.ServiceImpl;
import com.zeroone.star.j7.maintain.entity.Insurance;
import com.zeroone.star.j7.maintain.mapper.InsuranceMapper;
import com.zeroone.star.j7.maintain.service.IInsuranceService;
import com.zeroone.star.project.components.excel.ExcelComponent;
import com.zeroone.star.project.components.user.UserDTO;
import com.zeroone.star.project.components.user.UserHolder;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j7.maintain.InsuranceAddDTO;
import com.zeroone.star.project.dto.j7.maintain.InsuranceBatchDeleteDTO;
import com.zeroone.star.project.dto.j7.maintain.InsuranceModifyDTO;
import com.zeroone.star.project.query.j7.maintain.InsuranceQuery;
import com.zeroone.star.project.vo.j7.maintain.InsuranceExportVO;
import com.zeroone.star.project.vo.j7.maintain.InsuranceVO;
import jakarta.annotation.Resource;
import jakarta.servlet.http.HttpServletResponse;
import org.springframework.stereotype.Service;
import org.springframework.transaction.annotation.Transactional;
import org.springframework.util.StringUtils;

import java.io.IOException;
import java.math.BigDecimal;
import java.net.URLEncoder;
import java.nio.charset.StandardCharsets;
import java.time.LocalDateTime;
import java.util.List;

/**
 * <p>
 * 保险管理服务实现
 * </p>
 *
 * @author yuji
 * @version 1.0.0
 */
@Service
public class InsuranceServiceImpl extends ServiceImpl<InsuranceMapper, Insurance>
        implements IInsuranceService {

    private static final int VEHICLE = 1;
    private static final int TRAILER = 2;

    @Resource
    private UserHolder userHolder;

    @Resource
    private ExcelComponent excelComponent;

    @Override
    public PageDTO<InsuranceVO> queryInsurancePage(InsuranceQuery query) {
        validatePageQuery(query);
        Page<InsuranceVO> page = new Page<>(query.getPageIndex(), query.getPageSize());
        baseMapper.selectInsurancePage(page, query);
        return PageDTO.create(page);
    }

    @Override
    @Transactional(rollbackFor = Exception.class)
    public void addInsurance(InsuranceAddDTO dto) {
        validateInsuranceFields(dto);
        String policyNumber = dto.getPolicyNumber().trim();
        validatePolicyNumber(policyNumber, null);
        validateCompany(dto.getInsuranceCompanyCode());
        UserDTO currentUser = getCurrentUser();
        Long enterpriseId = resolveEnterpriseId(dto.getModuleType(), dto.getModuleId());
        LocalDateTime now = LocalDateTime.now();

        Insurance insurance = new Insurance();
        insurance.setEnterpriseId(enterpriseId);
        insurance.setModuleType(dto.getModuleType());
        insurance.setModuleId(dto.getModuleId());
        insurance.setInsuranceCompanyCode(dto.getInsuranceCompanyCode().trim());
        insurance.setPolicyNumber(policyNumber);
        insurance.setInsuranceType(dto.getInsuranceType());
        insurance.setInsuranceAmount(dto.getInsuranceAmount());
        insurance.setPolicyInsuranceAmount(dto.getPolicyInsuranceAmount());
        insurance.setEffectDate(dto.getEffectDate());
        insurance.setExpireDate(dto.getExpireDate());
        insurance.setEnrollDate(dto.getEnrollDate());
        insurance.setAttachment(dto.getAttachment());
        insurance.setRemark(dto.getRemark());
        insurance.setDeletedFlag(Boolean.FALSE);
        insurance.setCreateUserId(Convert.toLong(currentUser.getId()));
        insurance.setCreateUserName(currentUser.getUsername());
        insurance.setCreateTime(now);
        insurance.setUpdateTime(now);

        if (!save(insurance)) {
            throw new IllegalStateException("新增保险失败");
        }
    }

    @Override
    @Transactional(rollbackFor = Exception.class)
    public void modifyInsurance(InsuranceModifyDTO dto) {
        Insurance exists = getById(dto.getInsuranceId());
        if (exists == null) {
            throw new IllegalArgumentException("保险记录不存在或已删除");
        }
        validateInsuranceFields(dto);
        String policyNumber = dto.getPolicyNumber().trim();
        validatePolicyNumber(policyNumber, dto.getInsuranceId());
        validateCompany(dto.getInsuranceCompanyCode());
        UserDTO currentUser = getCurrentUser();
        Long enterpriseId = resolveEnterpriseId(dto.getModuleType(), dto.getModuleId());

        LambdaUpdateWrapper<Insurance> wrapper = new LambdaUpdateWrapper<>();
        wrapper.eq(Insurance::getInsuranceId, dto.getInsuranceId())
                .eq(Insurance::getDeletedFlag, Boolean.FALSE)
                .set(Insurance::getEnterpriseId, enterpriseId)
                .set(Insurance::getModuleType, dto.getModuleType())
                .set(Insurance::getModuleId, dto.getModuleId())
                .set(Insurance::getInsuranceCompanyCode, dto.getInsuranceCompanyCode().trim())
                .set(Insurance::getPolicyNumber, policyNumber)
                .set(Insurance::getInsuranceType, dto.getInsuranceType())
                .set(Insurance::getInsuranceAmount, dto.getInsuranceAmount())
                .set(Insurance::getPolicyInsuranceAmount, dto.getPolicyInsuranceAmount())
                .set(Insurance::getEffectDate, dto.getEffectDate())
                .set(Insurance::getExpireDate, dto.getExpireDate())
                .set(Insurance::getEnrollDate, dto.getEnrollDate())
                .set(Insurance::getAttachment, dto.getAttachment())
                .set(Insurance::getRemark, dto.getRemark())
                .set(Insurance::getUpdateUserId, Convert.toLong(currentUser.getId()))
                .set(Insurance::getUpdateUserName, currentUser.getUsername())
                .set(Insurance::getUpdateTime, LocalDateTime.now());
        if (!update(wrapper)) {
            throw new IllegalArgumentException("保险记录不存在或已删除");
        }
    }

    @Override
    @Transactional(rollbackFor = Exception.class)
    public void removeInsurance(InsuranceBatchDeleteDTO dto) {
        List<Long> ids = dto.getInsuranceIds().stream().distinct().toList();
        List<Insurance> records = listByIds(ids);
        if (records.size() != ids.size()) {
            throw new IllegalArgumentException("部分保险记录不存在或已删除，批量删除已取消");
        }
        UserDTO currentUser = getCurrentUser();
        LambdaUpdateWrapper<Insurance> wrapper = new LambdaUpdateWrapper<>();
        wrapper.in(Insurance::getInsuranceId, ids)
                .eq(Insurance::getDeletedFlag, Boolean.FALSE)
                .set(Insurance::getDeletedFlag, Boolean.TRUE)
                .set(Insurance::getUpdateUserId, Convert.toLong(currentUser.getId()))
                .set(Insurance::getUpdateUserName, currentUser.getUsername())
                .set(Insurance::getUpdateTime, LocalDateTime.now());
        if (!update(wrapper)) {
            throw new IllegalStateException("批量删除保险失败");
        }
    }

    @Override
    public void exportInsurance(InsuranceQuery query, HttpServletResponse response) {
        validateFilterQuery(query);
        List<InsuranceExportVO> data = baseMapper.selectInsuranceList(query).stream()
                .map(this::toExportVO)
                .toList();
        response.setContentType("application/vnd.openxmlformats-officedocument.spreadsheetml.sheet");
        response.setCharacterEncoding(StandardCharsets.UTF_8.name());
        String fileName = URLEncoder.encode("保险列表.xlsx", StandardCharsets.UTF_8)
                .replace("+", "%20");
        response.setHeader("Content-Disposition", "attachment;filename*=UTF-8''" + fileName);
        try {
            excelComponent.export("保险列表", response.getOutputStream(), InsuranceExportVO.class, data);
        } catch (IOException e) {
            throw new IllegalStateException("导出保险列表失败", e);
        }
    }

    private void validatePageQuery(InsuranceQuery query) {
        validateFilterQuery(query);
        if (query.getPageIndex() < 1 || query.getPageSize() < 1) {
            throw new IllegalArgumentException("页码和每页条数必须大于0");
        }
    }

    private void validateFilterQuery(InsuranceQuery query) {
        if (query == null) {
            throw new IllegalArgumentException("查询条件不能为空");
        }
        if (query.getPolicyNumber() != null && query.getPolicyNumber().length() > 100) {
            throw new IllegalArgumentException("保单号不能超过100个字符");
        }
        if (query.getInsuranceCompanyCode() != null
                && query.getInsuranceCompanyCode().length() > 100) {
            throw new IllegalArgumentException("保险公司代码不能超过100个字符");
        }
        if (query.getModuleType() != null
                && (query.getModuleType() < 1 || query.getModuleType() > 2)) {
            throw new IllegalArgumentException("保险对象类型只能是1车辆或2挂车");
        }
        if (query.getInsuranceType() != null
                && (query.getInsuranceType() < 1 || query.getInsuranceType() > 6)) {
            throw new IllegalArgumentException("保险类型必须在1到6之间");
        }
        if (query.getExpireDateStart() != null && query.getExpireDateEnd() != null
                && query.getExpireDateStart().isAfter(query.getExpireDateEnd())) {
            throw new IllegalArgumentException("到期日期起不能晚于到期日期止");
        }
    }

    private void validateInsuranceFields(InsuranceAddDTO dto) {
        if (dto.getInsuranceAmount() == null || dto.getInsuranceAmount().compareTo(BigDecimal.ZERO) < 0
                || dto.getPolicyInsuranceAmount() == null
                || dto.getPolicyInsuranceAmount().compareTo(BigDecimal.ZERO) < 0) {
            throw new IllegalArgumentException("保险金额和保险费用不能小于0");
        }
        if (dto.getEffectDate() != null && dto.getExpireDate() != null
                && dto.getEffectDate().isAfter(dto.getExpireDate())) {
            throw new IllegalArgumentException("投保时间不能晚于到期时间");
        }
    }

    private void validatePolicyNumber(String policyNumber, Long excludeInsuranceId) {
        if (baseMapper.countActivePolicyNumber(policyNumber, excludeInsuranceId) > 0) {
            throw new IllegalArgumentException("保单号已存在");
        }
    }

    private void validateCompany(String companyCode) {
        if (baseMapper.countActiveInsuranceCompany(companyCode.trim()) == 0) {
            throw new IllegalArgumentException("保险公司不存在");
        }
    }

    private Long resolveEnterpriseId(Integer moduleType, Long moduleId) {
        Long enterpriseId;
        if (Integer.valueOf(VEHICLE).equals(moduleType)) {
            enterpriseId = baseMapper.selectVehicleEnterpriseId(moduleId);
            if (enterpriseId == null) {
                throw new IllegalArgumentException("保险车辆不存在或已删除");
            }
        } else if (Integer.valueOf(TRAILER).equals(moduleType)) {
            enterpriseId = baseMapper.selectBracketEnterpriseId(moduleId);
            if (enterpriseId == null) {
                throw new IllegalArgumentException("保险挂车不存在或已删除");
            }
        } else {
            throw new IllegalArgumentException("保险对象类型只能是1车辆或2挂车");
        }
        return enterpriseId;
    }

    private UserDTO getCurrentUser() {
        UserDTO currentUser = userHolder.getCurrentUser();
        if (currentUser == null || !StringUtils.hasText(currentUser.getId())
                || !StringUtils.hasText(currentUser.getUsername())) {
            throw new IllegalStateException("未获取到当前登录用户");
        }
        return currentUser;
    }

    private InsuranceExportVO toExportVO(InsuranceVO source) {
        InsuranceExportVO target = new InsuranceExportVO();
        target.setPolicyNumber(source.getPolicyNumber());
        target.setInsuranceTypeName(source.getInsuranceTypeName());
        target.setInsuranceAmount(source.getInsuranceAmount());
        target.setPolicyInsuranceAmount(source.getPolicyInsuranceAmount());
        target.setEffectDate(source.getEffectDate());
        target.setExpireDate(source.getExpireDate());
        target.setEnrollDate(source.getEnrollDate());
        target.setRemark(source.getRemark());
        target.setInsuranceCompanyName(source.getInsuranceCompanyName());
        target.setModuleName(source.getModuleName());
        target.setCreateUserName(source.getCreateUserName());
        target.setCreateTime(source.getCreateTime());
        return target;
    }
}
