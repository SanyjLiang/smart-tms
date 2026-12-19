package com.zeroone.star.employee.fallback;

import com.zeroone.star.employee.client.EmployeeClient;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j1.employee.EmployeeAddForm;
import com.zeroone.star.project.dto.j1.employee.EmployeeBatchUpdateDepartmentForm;
import com.zeroone.star.project.dto.j1.employee.EmployeeUpdateForm;
import com.zeroone.star.project.query.j1.employee.EmployeeQuery;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j1.employee.EmployeeVO;
import lombok.extern.slf4j.Slf4j;
import org.springframework.cloud.openfeign.FallbackFactory;
import org.springframework.stereotype.Component;

import java.util.List;

/**
 * 员工服务不可用时的降级处理。
 */
@Slf4j
@Component
public class EmployeeClientFallbackFactory implements FallbackFactory<EmployeeClient> {

    @Override
    public EmployeeClient create(Throwable cause) {
        log.warn("员工服务调用失败", cause);
        return new UnavailableEmployeeClient();
    }

    private static final class UnavailableEmployeeClient implements EmployeeClient {

        private JsonVO<String> unavailable() {
            return JsonVO.fail("员工服务暂不可用");
        }

        @Override
        public JsonVO<PageDTO<EmployeeVO>> getEmployeePage(EmployeeQuery query) {
            return JsonVO.fail("员工服务暂不可用");
        }

        @Override
        public JsonVO<EmployeeVO> getEmployeeDetail(Long employeeId) {
            return JsonVO.fail("员工服务暂不可用");
        }

        @Override
        public JsonVO<String> createEmployee(EmployeeAddForm employeeAddForm) {
            return unavailable();
        }

        @Override
        public JsonVO<String> updateEmployee(EmployeeUpdateForm employeeUpdateForm) {
            return unavailable();
        }

        @Override
        public JsonVO<String> removeBatchByIds(List<Long> employeeIdList) {
            return unavailable();
        }

        @Override
        public JsonVO<String> resetPassword(Long employeeId) {
            return unavailable();
        }

        @Override
        public JsonVO<String> updateDisableStatus(Long employeeId) {
            return unavailable();
        }

        @Override
        public JsonVO<String> updateDepartmentBatch(EmployeeBatchUpdateDepartmentForm batchUpdateDepartmentForm) {
            return unavailable();
        }
    }
}
