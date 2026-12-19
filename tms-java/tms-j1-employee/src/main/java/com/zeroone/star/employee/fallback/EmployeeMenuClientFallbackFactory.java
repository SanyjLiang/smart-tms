package com.zeroone.star.employee.fallback;

import com.zeroone.star.employee.client.EmployeeMenuClient;
import com.zeroone.star.project.dto.j1.employee.EmployeeMenuUpdateForm;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j1.employee.EmployeeMenuTreeVO;
import lombok.extern.slf4j.Slf4j;
import org.springframework.cloud.openfeign.FallbackFactory;
import org.springframework.stereotype.Component;

/**
 * 员工权限服务不可用时的降级处理。
 */
@Slf4j
@Component
public class EmployeeMenuClientFallbackFactory implements FallbackFactory<EmployeeMenuClient> {

    private static final String UNAVAILABLE_MESSAGE = "员工权限服务暂不可用";

    @Override
    public EmployeeMenuClient create(Throwable cause) {
        log.warn("员工权限服务调用失败", cause);
        return new UnavailableEmployeeMenuClient();
    }

    private static final class UnavailableEmployeeMenuClient implements EmployeeMenuClient {

        @Override
        public JsonVO<EmployeeMenuTreeVO> getEmployeePermissions(Long employeeId) {
            return JsonVO.fail(UNAVAILABLE_MESSAGE);
        }

        @Override
        public JsonVO<String> updateEmployeePermissions(EmployeeMenuUpdateForm updateDTO) {
            return JsonVO.fail(UNAVAILABLE_MESSAGE);
        }
    }
}
