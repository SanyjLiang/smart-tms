package com.zeroone.star.employee.client;

import com.zeroone.star.employee.fallback.EmployeeClientFallbackFactory;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j1.employee.EmployeeAddForm;
import com.zeroone.star.project.dto.j1.employee.EmployeeBatchUpdateDepartmentForm;
import com.zeroone.star.project.dto.j1.employee.EmployeeUpdateForm;
import com.zeroone.star.project.query.j1.employee.EmployeeQuery;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j1.employee.EmployeeVO;
import org.springframework.cloud.openfeign.FeignClient;
import org.springframework.cloud.openfeign.SpringQueryMap;
import org.springframework.http.MediaType;
import org.springframework.web.bind.annotation.DeleteMapping;
import org.springframework.web.bind.annotation.GetMapping;
import org.springframework.web.bind.annotation.PathVariable;
import org.springframework.web.bind.annotation.PostMapping;
import org.springframework.web.bind.annotation.PutMapping;
import org.springframework.web.bind.annotation.RequestBody;

import java.util.List;

/**
 * 员工管理远程调用客户端。
 */
@FeignClient(
        name = "${sn.j1-employee:J1-EMPLOYEE}",
        contextId = "employeeClient",
        path = "/enterprise-office/organization/employees",
        fallbackFactory = EmployeeClientFallbackFactory.class
)
public interface EmployeeClient {

    @GetMapping("/query")
    JsonVO<PageDTO<EmployeeVO>> getEmployeePage(@SpringQueryMap EmployeeQuery query);

    @GetMapping("/{employeeId}")
    JsonVO<EmployeeVO> getEmployeeDetail(@PathVariable("employeeId") Long employeeId);

    @PostMapping(consumes = MediaType.APPLICATION_JSON_VALUE)
    JsonVO<String> createEmployee(@RequestBody EmployeeAddForm employeeAddForm);

    @PutMapping(consumes = MediaType.APPLICATION_JSON_VALUE)
    JsonVO<String> updateEmployee(@RequestBody EmployeeUpdateForm employeeUpdateForm);

    @DeleteMapping(value = "/batch", consumes = MediaType.APPLICATION_JSON_VALUE)
    JsonVO<String> removeBatchByIds(@RequestBody List<Long> employeeIdList);

    @PutMapping("/{employeeId}/password/reset")
    JsonVO<String> resetPassword(@PathVariable("employeeId") Long employeeId);

    @PutMapping("/{employeeId}/status")
    JsonVO<String> updateDisableStatus(@PathVariable("employeeId") Long employeeId);

    @PutMapping(value = "/batch/department", consumes = MediaType.APPLICATION_JSON_VALUE)
    JsonVO<String> updateDepartmentBatch(@RequestBody EmployeeBatchUpdateDepartmentForm batchUpdateDepartmentForm);
}
