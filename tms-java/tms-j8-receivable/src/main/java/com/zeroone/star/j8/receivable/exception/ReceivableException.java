package com.zeroone.star.j8.receivable.exception;

import com.zeroone.star.project.enums.ResultStatus;

/**
 * <p>
 * 描述：应收业务异常
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author wumeng
 * @version 1.0.0
 */
public class ReceivableException extends RuntimeException {

    private final ResultStatus status;

    public ReceivableException(String message) {
        super(message);
        this.status = ResultStatus.FAIL;
    }

    public ReceivableException(ResultStatus status, String message) {
        super(message);
        this.status = status;
    }

    public ResultStatus getStatus() {
        return status;
    }
}
