package com.zeroone.star.bizoffice.controller.enterprise;
import org.springframework.web.bind.MethodArgumentNotValidException;
import com.zeroone.star.bizoffice.controller.enterprise.businesssetting.BusinessSettingController;
import com.zeroone.star.bizoffice.controller.enterprise.invoice.InvoiceController;
import com.zeroone.star.project.vo.JsonVO;
import org.springframework.core.Ordered;
import org.springframework.core.annotation.Order;
import org.springframework.http.ResponseEntity;
import org.springframework.web.bind.annotation.ExceptionHandler;
import org.springframework.web.bind.annotation.RestControllerAdvice;
import org.springframework.web.server.ResponseStatusException;
import com.zeroone.star.bizoffice.controller.enterprise.bank.BankController;
import com.zeroone.star.bizoffice.controller.enterprise.flowconfig.FlowConfigController;
/**
 * <p>
 * 描述：业务设置、流程配置与发票接口业务异常响应
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author Peobot
 * @version 1.0.0
 */
@Order(Ordered.HIGHEST_PRECEDENCE)
@RestControllerAdvice(assignableTypes = {
        BusinessSettingController.class,
        InvoiceController.class,
        BankController.class,
        FlowConfigController.class
})
public class EnterpriseExceptionHandler {

    /**
     * 使用统一响应结构保留业务异常的HTTP状态
     * @param exception 业务异常
     * @return 错误响应
     */
    @ExceptionHandler(ResponseStatusException.class)
    public ResponseEntity<JsonVO<Void>> handleBusinessException(ResponseStatusException exception) {
        return ResponseEntity.status(exception.getStatusCode())
                .body(JsonVO.create(null, exception.getStatusCode().value(), exception.getReason()));
    }
    /**
     * 处理请求体字段校验异常
     */
    @ExceptionHandler(MethodArgumentNotValidException.class)
    public ResponseEntity<JsonVO<Void>> handleValidationException(
            MethodArgumentNotValidException exception) {

        String message = exception.getBindingResult()
                .getFieldErrors()
                .stream()
                .findFirst()
                .map(error -> error.getDefaultMessage())
                .orElse("请求参数校验失败");

        return ResponseEntity.badRequest()
                .body(JsonVO.create(null, 400, message));
    }
    
}
