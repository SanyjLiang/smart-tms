package com.zeroone.star.j8.transitcost.exception;

/**
 * <p>
 * 描述：业务校验异常（Service 校验链失败时抛出，由 Controller 统一转为失败响应）
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author 七洛1037
 * @version 1.0.0
 */
public class BusinessException extends RuntimeException {

    /**
     * 使用中文业务提示构造异常
     * @param message 业务提示信息
     */
    public BusinessException(String message) {
        super(message);
    }
}
