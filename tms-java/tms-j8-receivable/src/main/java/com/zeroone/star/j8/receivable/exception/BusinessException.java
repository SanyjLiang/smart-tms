package com.zeroone.star.j8.receivable.exception;

/**
 * <p>
 * 描述：业务校验异常
 * </p>
 * <p>Service 层校验不通过时抛出，Controller 捕获后转成 9999 的 JsonVO，message 带具体原因</p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author Featherwit022
 * @version 1.0.0
 */
public class BusinessException extends RuntimeException {

    private static final long serialVersionUID = 1L;

    public BusinessException(String message) {
        super(message);
    }
}