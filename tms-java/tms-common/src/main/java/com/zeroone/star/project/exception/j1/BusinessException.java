package com.zeroone.star.project.exception.j1;

import java.io.Serial;

/**
 * J1 组通用业务异常。
 *
 * <p>表示参数格式合法、但业务规则不满足的场景。异常消息可以直接展示给前端。</p>
 *
 * @author zeroone
 * @version 1.0.0
 */
public class BusinessException extends RuntimeException {

    @Serial
    private static final long serialVersionUID = 1L;

    public BusinessException(String message) {
        super(message);
    }

    public BusinessException(String message, Throwable cause) {
        super(message, cause);
    }
}
