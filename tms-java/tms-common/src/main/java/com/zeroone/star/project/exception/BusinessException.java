package com.zeroone.star.project.exception;

import com.zeroone.star.project.enums.ResultStatus;
import lombok.Getter;

/** 携带项目业务码，由既有GlobalExceptionHandler统一包装。 */
@Getter
public class BusinessException extends RuntimeException {
    private final ResultStatus status;

    public BusinessException(ResultStatus status, String message) {
        super(message);
        this.status = status;
    }
}
