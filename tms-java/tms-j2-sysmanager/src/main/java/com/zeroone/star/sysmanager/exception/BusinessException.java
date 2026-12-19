package com.zeroone.star.sysmanager.exception;

/**
 * <p>
 * 描述：可预期的业务异常
 * </p>
 * 只用于能明确提示给用户的业务失败，例如：
 * 文件不存在、文件扩展名不合法、文件分类错误、文件Key格式错误、用户未登录等。
 * 由 BusinessExceptionHandler 统一转换为 JsonVO.fail(message) 返回（code 9999）。
 * 数据库中断、空指针、FastDFS 连接失败等技术故障不要使用本异常。
 */
public class BusinessException extends RuntimeException {

    /**
     * 只携带提示信息
     * @param message 可直接展示给用户的业务提示
     */
    public BusinessException(String message) {
        super(message);
    }

    /**
     * 携带提示信息与原始异常（用于日志保留堆栈）
     * @param message 可直接展示给用户的业务提示
     * @param cause   原始异常
     */
    public BusinessException(String message, Throwable cause) {
        super(message, cause);
    }
}
