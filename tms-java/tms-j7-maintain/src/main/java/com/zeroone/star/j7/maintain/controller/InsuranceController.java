package com.zeroone.star.j7.maintain.controller;

import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j7.maintain.InsuranceAddDTO;
import com.zeroone.star.project.dto.j7.maintain.InsuranceBatchDeleteDTO;
import com.zeroone.star.project.dto.j7.maintain.InsuranceModifyDTO;
import com.zeroone.star.project.j7.maintain.InsuranceApis;
import com.zeroone.star.project.query.j7.maintain.InsuranceQuery;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j7.maintain.InsuranceVO;
import com.zeroone.star.j7.maintain.service.IInsuranceService;
import jakarta.annotation.Resource;
import jakarta.servlet.http.HttpServletResponse;
import jakarta.validation.Valid;
import org.springframework.validation.annotation.Validated;
import org.springframework.web.bind.annotation.DeleteMapping;
import org.springframework.web.bind.annotation.GetMapping;
import org.springframework.web.bind.annotation.PostMapping;
import org.springframework.web.bind.annotation.PutMapping;
import org.springframework.web.bind.annotation.RequestBody;
import org.springframework.web.bind.annotation.RequestMapping;
import org.springframework.web.bind.annotation.RestController;

/**
 * <p>
 * 描述：保险管理控制器
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author j7组
 * @version 1.0.0
 */
@RestController
@RequestMapping("/insurance")
@Validated
public class InsuranceController implements InsuranceApis {

    @Resource
    private IInsuranceService insuranceService;

    @Override
    @GetMapping("/page/query")
    public JsonVO<PageDTO<InsuranceVO>> queryInsurancePage(@Valid InsuranceQuery query) {
        return JsonVO.success(insuranceService.queryInsurancePage(query));
    }

    @Override
    @PostMapping("/add")
    public JsonVO<Void> addInsurance(@RequestBody @Valid InsuranceAddDTO dto) {
        insuranceService.addInsurance(dto);
        return JsonVO.success(null);
    }

    @Override
    @PutMapping("/modify")
    public JsonVO<Void> modifyInsurance(@RequestBody @Valid InsuranceModifyDTO dto) {
        insuranceService.modifyInsurance(dto);
        return JsonVO.success(null);
    }

    @Override
    @DeleteMapping("/delete")
    public JsonVO<Void> removeInsurance(@RequestBody @Valid InsuranceBatchDeleteDTO dto) {
        insuranceService.removeInsurance(dto);
        return JsonVO.success(null);
    }

    @Override
    @GetMapping("/export")
    public void exportInsurance(InsuranceQuery query, HttpServletResponse response) {
        insuranceService.exportInsurance(query, response);
    }
}
