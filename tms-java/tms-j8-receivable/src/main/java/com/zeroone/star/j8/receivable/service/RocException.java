package com.zeroone.star.j8.receivable.service;

import com.zeroone.star.project.enums.ResultStatus;
import lombok.Getter;

@Getter
public class RocException extends RuntimeException {
    private final ResultStatus status;

    public RocException(ResultStatus status, String message) {
        super(message);
        this.status = status;
    }
}
