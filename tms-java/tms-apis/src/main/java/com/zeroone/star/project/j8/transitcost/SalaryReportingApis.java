package com.zeroone.star.project.j8.transitcost;


import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j8.transitcost.SalaryAddDTO;
import com.zeroone.star.project.dto.j8.transitcost.SalaryConfirmFlagDTO;
import com.zeroone.star.project.dto.j8.transitcost.SalaryDTO;
import com.zeroone.star.project.query.j8.transitcost.SalaryQuery;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j8.transitcost.SalaryVO;
import io.swagger.v3.oas.annotations.Operation;
import io.swagger.v3.oas.annotations.responses.ApiResponse;
import io.swagger.v3.oas.annotations.responses.ApiResponses;
import io.swagger.v3.oas.annotations.tags.Tag;
import jakarta.validation.Valid;
import org.springframework.http.MediaType;
import org.springframework.web.bind.annotation.DeleteMapping;
import org.springframework.web.bind.annotation.GetMapping;
import org.springframework.web.bind.annotation.PostMapping;
import org.springframework.web.bind.annotation.PutMapping;
import org.springframework.web.bind.annotation.RequestBody;

/**
 * 描述：工资填报对应接口
 * @author smartass
 * @version 1.0
 */
@Tag(name = "工资填报", description = "工资填报页面工资信息相关接口")
@ApiResponses({
        @ApiResponse(responseCode = "200", description = "成功，body.code=10000"),
        @ApiResponse(responseCode = "9995", description = "参数校验失败，HTTP 200，body.code=9995，body.data 为 [字段名]提示"),
        @ApiResponse(responseCode = "9999", description = "业务失败，HTTP 200，body.code=9999，body.message 为失败原因"),
        @ApiResponse(responseCode = "9994", description = "服务器内部错误，HTTP 200，body.code=9994"),
        @ApiResponse(responseCode = "401", description = "未登录或 TOKEN 已过期，body.code=401")
})
public interface SalaryReportingApis {

    @Operation(summary = "条件+分页查询")
    @GetMapping(value = "query-by-condition", produces = MediaType.APPLICATION_JSON_VALUE)
    JsonVO<PageDTO<SalaryVO>> querySalaryByCondition(SalaryQuery salaryQuery);

    @Operation(summary = "添加工资")
    @PostMapping(value = "add-salary", consumes = MediaType.APPLICATION_JSON_VALUE, produces = MediaType.APPLICATION_JSON_VALUE)
    JsonVO<String> addSalary(@RequestBody @Valid SalaryAddDTO salaryAddDTO);

    @Operation(summary = "修改工资")
    @PutMapping(value = "modify-salary", consumes = MediaType.APPLICATION_JSON_VALUE, produces = MediaType.APPLICATION_JSON_VALUE)
    JsonVO<String> modifySalary(@RequestBody @Valid SalaryDTO salaryDTO);

    @Operation(summary = "删除工资", description = "按运单号删除；已确认的工资需先反确认")
    @DeleteMapping(value = "remove-salary", consumes = MediaType.APPLICATION_JSON_VALUE, produces = MediaType.APPLICATION_JSON_VALUE)
    JsonVO<String> removeSalary(@RequestBody @Valid SalaryDTO salaryDTO);

    @Operation(summary = "确认和反确认")
    @PutMapping(value = "modify-salary-confirm-flag", consumes = MediaType.APPLICATION_JSON_VALUE, produces = MediaType.APPLICATION_JSON_VALUE)
    JsonVO<String> modifySalaryConfirmFlag(@RequestBody @Valid SalaryConfirmFlagDTO salaryConfirmFlagDTO);
}