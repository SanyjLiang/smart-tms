package com.zeroone.star.employee.client;

import com.zeroone.star.employee.fallback.EmployeeMenuClientFallbackFactory;
import com.zeroone.star.project.dto.j1.employee.EmployeeMenuUpdateForm;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j1.employee.EmployeeMenuTreeVO;
import org.springframework.cloud.openfeign.FeignClient;
import org.springframework.http.MediaType;
import org.springframework.web.bind.annotation.GetMapping;
import org.springframework.web.bind.annotation.PathVariable;
import org.springframework.web.bind.annotation.PutMapping;
import org.springframework.web.bind.annotation.RequestBody;

/**
 * 员工权限远程调用客户端。
 */
@FeignClient(
        name = "${sn.j1-employee:J1-EMPLOYEE}",
        contextId = "employeeMenuClient",
        path = "/enterprise-office/organization/employee-permissions",
        fallbackFactory = EmployeeMenuClientFallbackFactory.class
)
public interface EmployeeMenuClient {

    @GetMapping("/{employeeId}")
    JsonVO<EmployeeMenuTreeVO> getEmployeePermissions(@PathVariable("employeeId") Long employeeId);

    @PutMapping(consumes = MediaType.APPLICATION_JSON_VALUE)
    JsonVO<String> updateEmployeePermissions(@RequestBody EmployeeMenuUpdateForm updateDTO);
}
