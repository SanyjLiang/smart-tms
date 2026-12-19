package com.zeroone.star.sysmanager.exception;

import com.zeroone.star.project.enums.ResultStatus;
import lombok.Getter;

/** 菜单业务校验失败，沿用项目统一响应码。 */
@Getter
public class MenuBusinessException extends RuntimeException {
    private final ResultStatus status;

    public MenuBusinessException(String message) {
        this(message, ResultStatus.FAIL);
    }

    public MenuBusinessException(String message, ResultStatus status) {
        super(message);
        this.status = status;
    }
}
