package com.zeroone.star.project.exception;

import cn.hutool.json.JSONException;
import com.zeroone.star.project.enums.ResultStatus;
import com.zeroone.star.project.exception.j1.BusinessException;
import jakarta.validation.ConstraintViolation;
import jakarta.validation.ConstraintViolationException;
import jakarta.validation.Path;
import lombok.AllArgsConstructor;
import lombok.extern.slf4j.Slf4j;
import org.springframework.dao.DataAccessException;
import org.springframework.transaction.TransactionException;
import org.springframework.validation.BindException;
import org.springframework.validation.BindingResult;
import org.springframework.validation.FieldError;
import org.springframework.web.HttpMediaTypeException;
import org.springframework.web.bind.MethodArgumentNotValidException;
import org.springframework.web.bind.MissingServletRequestParameterException;
import org.springframework.web.bind.annotation.ExceptionHandler;
import org.springframework.web.bind.annotation.RestControllerAdvice;
import org.springframework.web.method.annotation.MethodArgumentTypeMismatchException;
import org.springframework.http.converter.HttpMessageNotReadableException;
import org.springframework.web.servlet.resource.NoResourceFoundException;
import org.springframework.web.multipart.support.MissingServletRequestPartException;

import java.util.List;
import java.util.stream.StreamSupport;

/**
 * <p>
 * 描述：全局异常捕获处理
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author 阿伟学长
 * @version 1.0.0
 */
@Slf4j
@RestControllerAdvice
@AllArgsConstructor
public class GlobalExceptionHandler {
    /**
     * 响应数据包装器
     */
    private EhResultWrapper wrapper;

    /**
     * J1 组业务异常处理。
     *
     * <p>HTTP 状态保持 200，业务结果通过响应体 code=9999 表达，符合当前前后端约定。</p>
     *
     * @param e 业务异常
     * @return 统一失败响应
     */
    @ExceptionHandler(BusinessException.class)
    public Object businessExceptionHandler(BusinessException e) {
        return wrapper.getResult(e.getMessage(), ResultStatus.FAIL);
    }

    /**
     * 公共业务异常处理（J9 组使用），按异常携带的 ResultStatus 返回业务码。
     */
    @ExceptionHandler(com.zeroone.star.project.exception.BusinessException.class)
    public Object commonBusinessExceptionHandler(com.zeroone.star.project.exception.BusinessException e) {
        return wrapper.getResult(e.getMessage(), e.getStatus());
    }

    /**
     * 数据库操作及事务异常处理，避免暴露 SQL 与连接信息。
     */
    @ExceptionHandler({DataAccessException.class, TransactionException.class})
    public Object dataAccessExceptionHandler(RuntimeException e) {
        log.error("数据库操作或事务失败", e);
        return wrapper.getResult("数据操作暂时失败，请稍后重试", ResultStatus.SERVER_BUSY);
    }
    /**
     * 请求头用户信息解析失败。
     *
     * @param e JSON 解析异常
     * @return 参数异常响应
     */
    @ExceptionHandler(JSONException.class)
    public Object jsonExceptionHandler(JSONException e) {
        return wrapper.getResult("用户信息或请求参数格式不正确", ResultStatus.PARAMS_INVALID);
    }

    /**
     * 路径变量或查询参数类型转换失败。
     *
     * @param e 类型转换异常
     * @return 参数异常响应
     */
    @ExceptionHandler(MethodArgumentTypeMismatchException.class)
    public Object argumentTypeMismatchHandler(MethodArgumentTypeMismatchException e) {
        return wrapper.getResult("[" + e.getName() + "]参数类型或格式错误", ResultStatus.PARAMS_INVALID);
    }

    /**
     * 请求体 JSON 无法反序列化。
     *
     * @param e 请求体解析异常
     * @return 参数异常响应
     */
    @ExceptionHandler(HttpMessageNotReadableException.class)
    public Object requestBodyReadHandler(HttpMessageNotReadableException e) {
        return wrapper.getResult("请求体缺失或JSON字段格式错误，请检查日期、数字及JSON语法", ResultStatus.PARAMS_INVALID);
    }

    /**
     * 系统通用异常处理
     * @param e 异常数据对象
     * @return 返回异常信息回显数据
     */
    @ExceptionHandler(value = Exception.class)
    public Object exceptionHandler(Exception e) {
        if (e instanceof HttpMediaTypeException) {
            log.warn("请求 Content-Type 不合法", e);
            return wrapper.getResult(ResultStatus.CONTENT_TYPE_ERR.getMessage(), ResultStatus.CONTENT_TYPE_ERR);
        }
        log.error("未处理的服务异常", e);
        return wrapper.getResult(ResultStatus.SERVER_ERROR.getMessage(), ResultStatus.SERVER_ERROR);
    }

    /**
     * requestBody参数校验异常处理
     * @param e 异常数据对象
     * @return 返回异常信息回显数据
     */
    @ExceptionHandler(value = {MethodArgumentNotValidException.class, BindException.class})
    public Object methodArgumentNotValidHandler(Exception e) {
        BindingResult bindingResult;
        if (e instanceof MethodArgumentNotValidException me) {
            //@RequestBody参数校验
            bindingResult = me.getBindingResult();
        } else {
            //@ModelAttribute参数校验
            bindingResult = ((BindException) e).getBindingResult();
        }
        FieldError fieldError = bindingResult.getFieldError();
        String data;
        if (fieldError != null) {
            data = "[" + fieldError.getField() + "]" + fieldError.getDefaultMessage();
        } else if (bindingResult.getGlobalError() != null) {
            data = bindingResult.getGlobalError().getDefaultMessage();
        } else {
            data = "请求参数不合法";
        }
        return wrapper.getResult(data, ResultStatus.PARAMS_INVALID);
    }

    /**
     * requestParam参数校验异常处理
     * @param e 异常数据对象
     * @return 返回异常信息回显数据
     */
    @ExceptionHandler(value = {ConstraintViolationException.class, MissingServletRequestParameterException.class})
    public Object constraintViolationHandler(Exception e) {
        String field = "";
        String msg = "";
        if (e instanceof ConstraintViolationException ce) {
            ConstraintViolation<?> constraint = ce.getConstraintViolations().stream().findFirst().orElse(null);
            if (constraint != null) {
                List<Path.Node> pathList = StreamSupport.stream(constraint.getPropertyPath().spliterator(), false).toList();
                field = pathList.isEmpty() ? "参数" : pathList.get(pathList.size() - 1).getName();
                msg = constraint.getMessage();
            }
        } else {
            // 非JSR标准返回的异常，要自定义提示文本
            field = ((MissingServletRequestParameterException) e).getParameterName();
            msg = "参数值缺失";
        }
        return wrapper.getResult("[" + field + "]" + msg, ResultStatus.PARAMS_INVALID);
    }

    /**
     * 接口不存在异常处理
     * <p>请求路径没有匹配的 Controller（例如接口尚未发布或前端路径写错）时，
     * 返回功能尚未实现并带上真实请求路径，避免前端把缺接口当成 500 服务器错误。</p>
     * @param e 异常数据对象
     * @return 返回异常信息回显数据
     */
    @ExceptionHandler(value = NoResourceFoundException.class)
    public Object noResourceFoundHandler(NoResourceFoundException e) {
        return wrapper.getResult("接口不存在：" + e.getResourcePath(), ResultStatus.API_UN_IMPL);
    }

    /**
     * 业务层参数格式异常处理
     * @param e 异常数据对象
     * @return 返回异常信息回显数据
     */
    @ExceptionHandler(value = ParamFormatException.class)
    public Object paramFormatHandler(ParamFormatException e) {
        return wrapper.getResult(e.getMessage(), ResultStatus.PARAMS_INVALID);
    }

    /**
     * 上传请求缺少文件部分。
     */
    @ExceptionHandler(MissingServletRequestPartException.class)
    public Object requestPartMissingHandler(MissingServletRequestPartException e) {
        return wrapper.getResult("[" + e.getRequestPartName() + "]参数值缺失", ResultStatus.PARAMS_INVALID);
    }
}