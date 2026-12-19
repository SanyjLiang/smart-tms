package com.zeroone.star.bizoffice.controller.pic;

import com.zeroone.star.project.vo.JsonVO;
import org.springframework.core.Ordered;
import org.springframework.core.annotation.Order;
import org.springframework.http.ResponseEntity;
import org.springframework.web.bind.annotation.ExceptionHandler;
import org.springframework.web.bind.annotation.RestControllerAdvice;
import org.springframework.web.server.ResponseStatusException;

/**
 * <p>
 * 描述：APP轮播接口业务异常响应
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author 年年年年
 * @version 1.0.0
 */
@Order(Ordered.HIGHEST_PRECEDENCE)
@RestControllerAdvice(assignableTypes = PicController.class)
public class PicExceptionHandler {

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
}
