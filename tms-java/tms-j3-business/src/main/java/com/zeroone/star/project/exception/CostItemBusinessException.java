package com.zeroone.star.project.exception;

/**
 * <p>
 * 费用项目业务异常。
 * </p>
 *
 * @author Sherry
 * @since 2026-11-24
 */
public class CostItemBusinessException extends RuntimeException {

    private static final long serialVersionUID = 1L;

    public CostItemBusinessException(String message) {
        super(message);
    }
}
