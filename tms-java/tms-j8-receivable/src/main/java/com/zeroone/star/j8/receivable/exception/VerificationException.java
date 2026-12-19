package com.zeroone.star.j8.receivable.exception;

import com.zeroone.star.project.enums.ResultStatus;

/**
 * <p>
 * 描述：核销业务异常
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author saber
 * @version 1.0.0
 */
public class VerificationException extends RuntimeException
{

    private final ResultStatus status;

    public VerificationException(String message) {
        super(message);
        this.status = ResultStatus.FAIL;          // 默认 9999 操作失败
    }

    public VerificationException(ResultStatus status, String message) {
        super(message);
        this.status = status;
    }

}
