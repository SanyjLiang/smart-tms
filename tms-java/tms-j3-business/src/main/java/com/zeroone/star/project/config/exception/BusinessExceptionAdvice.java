package com.zeroone.star.project.config.exception;

import com.zeroone.star.project.enums.ResultStatus;
import com.zeroone.star.project.vo.JsonVO;
import io.swagger.v3.oas.annotations.Hidden;
import jakarta.validation.ConstraintViolation;
import jakarta.validation.ConstraintViolationException;
import lombok.extern.slf4j.Slf4j;
import org.springframework.beans.TypeMismatchException;
import org.springframework.dao.DataAccessException;
import org.springframework.http.HttpStatus;
import org.springframework.http.converter.HttpMessageNotReadableException;
import org.springframework.validation.BindException;
import org.springframework.validation.FieldError;
import org.springframework.web.HttpMediaTypeException;
import org.springframework.web.bind.MethodArgumentNotValidException;
import org.springframework.web.bind.MissingServletRequestParameterException;
import org.springframework.web.bind.ServletRequestBindingException;
import org.springframework.web.bind.annotation.ExceptionHandler;
import org.springframework.web.bind.annotation.ResponseStatus;
import org.springframework.web.bind.annotation.RestControllerAdvice;

/**
 * <p>
 * 描述：j3 业务资料服务全局异常统一处理（为未自定义 @ExceptionHandler 的控制器提供统一 JsonVO 响应）
 * </p>
 *
 * @author j3
 * @since 2026-11-30
 */
@Hidden
@Slf4j
@RestControllerAdvice
public class BusinessExceptionAdvice {

    @ExceptionHandler({IllegalArgumentException.class, IllegalStateException.class})
    public JsonVO<Void> handleBusinessException(RuntimeException exception) {
        return JsonVO.fail(exception.getMessage());
    }

    @ExceptionHandler({MethodArgumentNotValidException.class, BindException.class})
    @ResponseStatus(HttpStatus.BAD_REQUEST)
    public JsonVO<Void> handleBindException(BindException exception) {
        FieldError error = exception.getBindingResult().getFieldError();
        if (error == null) {
            return JsonVO.create(null, ResultStatus.PARAMS_INVALID);
        }
        String reason = error.isBindingFailure() ? "格式不正确" : error.getDefaultMessage();
        return JsonVO.create(null, ResultStatus.PARAMS_INVALID.getCode(),
                "[" + error.getField() + "]" + reason);
    }

    @ExceptionHandler(ConstraintViolationException.class)
    @ResponseStatus(HttpStatus.BAD_REQUEST)
    public JsonVO<Void> handleConstraintViolation(ConstraintViolationException exception) {
        ConstraintViolation<?> violation = exception.getConstraintViolations()
                .stream()
                .findFirst()
                .orElse(null);
        if (violation == null) {
            return JsonVO.create(null, ResultStatus.PARAMS_INVALID);
        }
        String path = violation.getPropertyPath().toString();
        int idx = path.lastIndexOf('.');
        String field = idx >= 0 ? path.substring(idx + 1) : path;
        return JsonVO.create(null, ResultStatus.PARAMS_INVALID.getCode(),
                "[" + field + "]" + violation.getMessage());
    }

    @ExceptionHandler(MissingServletRequestParameterException.class)
    @ResponseStatus(HttpStatus.BAD_REQUEST)
    public JsonVO<Void> handleMissingParam(MissingServletRequestParameterException exception) {
        return JsonVO.create(null, ResultStatus.PARAMS_INVALID.getCode(),
                "[" + exception.getParameterName() + "]参数值缺失");
    }

    @ExceptionHandler({
            TypeMismatchException.class,
            ServletRequestBindingException.class,
            HttpMessageNotReadableException.class,
            HttpMediaTypeException.class
    })
    @ResponseStatus(HttpStatus.BAD_REQUEST)
    public JsonVO<Void> handleInvalidRequest(Exception exception) {
        log.debug("请求参数或消息体解析失败", exception);
        return JsonVO.create(null, ResultStatus.PARAMS_INVALID);
    }

    @ExceptionHandler(DataAccessException.class)
    @ResponseStatus(HttpStatus.INTERNAL_SERVER_ERROR)
    public JsonVO<Void> handleDataAccessException(DataAccessException exception) {
        log.error("业务资料数据库访问异常", exception);
        return JsonVO.create(null, ResultStatus.SERVER_ERROR);
    }

    @ExceptionHandler(Exception.class)
    @ResponseStatus(HttpStatus.INTERNAL_SERVER_ERROR)
    public JsonVO<Void> handleUnexpectedException(Exception exception) {
        log.error("业务资料接口未预期异常", exception);
        return JsonVO.create(null, ResultStatus.SERVER_ERROR);
    }
}
