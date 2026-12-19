package com.zeroone.star.j8.transitcost.controller;

import com.zeroone.star.j8.transitcost.bo.SalaryBO;
import com.zeroone.star.j8.transitcost.exception.BusinessException;
import com.zeroone.star.j8.transitcost.service.ICarCostBasicInfoService;
import com.zeroone.star.j8.transitcost.service.impl.MsSalaryMapper;
import com.zeroone.star.project.components.user.UserDTO;
import com.zeroone.star.project.components.user.UserHolder;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j8.transitcost.SalaryAddDTO;
import com.zeroone.star.project.dto.j8.transitcost.SalaryConfirmFlagDTO;
import com.zeroone.star.project.dto.j8.transitcost.SalaryDTO;
import com.zeroone.star.project.j8.transitcost.SalaryReportingApis;
import com.zeroone.star.project.query.j8.transitcost.SalaryQuery;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j8.transitcost.SalaryVO;
import jakarta.annotation.Resource;
import org.springframework.validation.annotation.Validated;
import org.springframework.web.bind.annotation.RequestMapping;
import org.springframework.web.bind.annotation.RestController;

/**
 * <p>
 * 工资填报 前端控制器
 * </p>
 *
 * @author 七洛1037
 * @since 2026-11-23
 */
@RestController
@RequestMapping("/salary")
@Validated
public class SalaryReportingController implements SalaryReportingApis {

    @Resource
    ICarCostBasicInfoService service;

    @Resource
    MsSalaryMapper msSalaryMapper;

    @Resource
    UserHolder userHolder;

    @Override
    public JsonVO<PageDTO<SalaryVO>> querySalaryByCondition(SalaryQuery salaryQuery) {
        return JsonVO.success(service.querySalaryPage(salaryQuery, getEnterpriseId()));
    }

    @Override
    public JsonVO<String> addSalary(SalaryAddDTO salaryAddDTO) {
        try {
            // 领域转换：表单DTO → 工资业务对象
            SalaryBO salaryBO = msSalaryMapper.salaryAddDtoToSalaryBO(salaryAddDTO);
            return JsonVO.success(service.addSalary(salaryBO, getEnterpriseId()));
        } catch (BusinessException e) {
            return JsonVO.fail(e.getMessage());
        }
    }

    @Override
    public JsonVO<String> modifySalary(SalaryDTO salaryDTO) {
        try {
            // 领域转换：表单DTO → 工资业务对象
            SalaryBO salaryBO = msSalaryMapper.salaryDtoToSalaryBO(salaryDTO);
            service.modifySalary(salaryBO, getEnterpriseId());
            return JsonVO.success(null);
        } catch (BusinessException e) {
            return JsonVO.fail(e.getMessage());
        }
    }

    @Override
    public JsonVO<String> removeSalary(SalaryDTO salaryDTO) {
        try {
            service.removeSalary(salaryDTO, getEnterpriseId());
            return JsonVO.success("删除成功");
        } catch (BusinessException e) {
            return JsonVO.fail(e.getMessage());
        }
    }

    @Override
    public JsonVO<String> modifySalaryConfirmFlag(SalaryConfirmFlagDTO salaryConfirmFlagDTO) {
        try {
            service.modifySalaryConfirmFlag(salaryConfirmFlagDTO, getEnterpriseId());
            return JsonVO.success("操作成功");
        } catch (BusinessException e) {
            return JsonVO.fail(e.getMessage());
        }
    }

    /**
     * 从登录上下文获取当前企业id（服务端注入，前端不传）
     * @return 企业id；未登录时返回 null
     */
    private Long getEnterpriseId() {
        UserDTO currentUser = userHolder.getCurrentUser();
        return currentUser == null ? null : currentUser.getEnterpriseId();
    }
}
