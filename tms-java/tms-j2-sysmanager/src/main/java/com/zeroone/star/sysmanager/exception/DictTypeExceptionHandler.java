package com.zeroone.star.sysmanager.exception;

import com.zeroone.star.project.enums.ResultStatus;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.sysmanager.controller.DictTypeController;
import lombok.extern.slf4j.Slf4j;
import org.springframework.core.Ordered;
import org.springframework.core.annotation.Order;
import org.springframework.http.converter.HttpMessageNotReadableException;
import org.springframework.validation.BindException;
import org.springframework.validation.FieldError;
import org.springframework.web.HttpMediaTypeException;
import org.springframework.web.bind.MissingServletRequestParameterException;
import org.springframework.web.bind.annotation.ExceptionHandler;
import org.springframework.web.bind.annotation.RestControllerAdvice;
import org.springframework.web.method.annotation.MethodArgumentTypeMismatchException;

/**
 * <p>
 * 描述：仅处理字典类型接口的参数、业务及系统异常
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author 世界
 * @version 1.0.0
 */
@Slf4j
// 优先于通用异常处理器处理字典类型接口异常。
@Order(Ordered.HIGHEST_PRECEDENCE)
@RestControllerAdvice(assignableTypes = DictTypeController.class)
public class DictTypeExceptionHandler {

    /** 将字典类型业务异常转换为统一响应。 */
    @ExceptionHandler(DictTypeException.class)
    public JsonVO<Void> handleBusiness(DictTypeException e) {
        return JsonVO.create(null, e.getResultStatus().getCode(), e.getMessage());
    }

    /** 统一处理参数绑定、缺失、类型错误及非法JSON。 */
    @ExceptionHandler({BindException.class, MissingServletRequestParameterException.class,
            MethodArgumentTypeMismatchException.class, HttpMessageNotReadableException.class})
    public JsonVO<Void> handleParameter(Exception e) {
        String message = "请求参数不正确";
        if (e instanceof BindException binding) {
            // 返回首个字段错误，便于定位参数问题。
            FieldError error = binding.getBindingResult().getFieldError();
            if (error != null) {
                message = "[" + error.getField() + "]" + error.getDefaultMessage();
            }
        } else if (e instanceof MissingServletRequestParameterException missing) {
            message = "[" + missing.getParameterName() + "]参数不能为空";
        } else if (e instanceof MethodArgumentTypeMismatchException mismatch) {
            message = "[" + mismatch.getName() + "]参数类型不正确";
        } else if (e instanceof HttpMessageNotReadableException) {
            message = "请求体不能为空且必须为合法JSON";
        }
        return JsonVO.create(null, ResultStatus.PARAMS_INVALID.getCode(), message);
    }

    /** 将媒体类型异常转换为统一错误响应。 */
    @ExceptionHandler(HttpMediaTypeException.class)
    public JsonVO<Void> handleContentType(HttpMediaTypeException e) {
        return JsonVO.create(null, ResultStatus.CONTENT_TYPE_ERR.getCode(), "请求Content-Type不正确");
    }

    /** 记录未预期异常，并向前端返回统一提示。 */
    @ExceptionHandler(Exception.class)
    public JsonVO<Void> handleUnexpected(Exception e) {
        // 日志保留完整异常，响应不暴露SQL等内部信息。
        log.error("字典类型接口处理失败", e);
        return JsonVO.create(null, ResultStatus.SERVER_ERROR.getCode(), "服务处理失败，请稍后重试");
    }
}
