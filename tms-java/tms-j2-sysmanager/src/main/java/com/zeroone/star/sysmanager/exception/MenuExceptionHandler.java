package com.zeroone.star.sysmanager.exception;

import com.zeroone.star.project.enums.ResultStatus;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.sysmanager.controller.MenuController;
import lombok.extern.slf4j.Slf4j;
import org.springframework.core.Ordered;
import org.springframework.core.annotation.Order;
import org.springframework.dao.DataAccessException;
import org.springframework.http.converter.HttpMessageNotReadableException;
import org.springframework.validation.BindException;
import org.springframework.web.bind.annotation.ExceptionHandler;
import org.springframework.web.bind.annotation.RestControllerAdvice;
import org.springframework.web.method.annotation.MethodArgumentTypeMismatchException;

/** 仅处理菜单控制器的预期异常，不改动其他模块的异常策略。 */
@Slf4j
@Order(Ordered.HIGHEST_PRECEDENCE)
@RestControllerAdvice(assignableTypes = MenuController.class)
public class MenuExceptionHandler {
    @ExceptionHandler(MenuBusinessException.class)
    public JsonVO<Void> business(MenuBusinessException e) {
        return JsonVO.create(null, e.getStatus().getCode(), e.getMessage());
    }

    @ExceptionHandler(BindException.class)
    public JsonVO<Void> validation(BindException e) {
        var field = e.getBindingResult().getFieldError();
        String message = field == null ? "菜单参数不合法" : "[" + field.getField() + "]" + field.getDefaultMessage();
        return JsonVO.create(null, ResultStatus.PARAMS_INVALID.getCode(), message);
    }

    @ExceptionHandler({HttpMessageNotReadableException.class, MethodArgumentTypeMismatchException.class})
    public JsonVO<Void> unreadable(Exception e) {
        return JsonVO.create(null, ResultStatus.PARAMS_INVALID.getCode(), "请求JSON、字段名称或字段类型不合法");
    }

    @ExceptionHandler(DataAccessException.class)
    public JsonVO<Void> database(DataAccessException e) {
        log.error("菜单数据操作失败", e);
        return JsonVO.fail("菜单数据操作失败，请稍后重试");
    }
}
