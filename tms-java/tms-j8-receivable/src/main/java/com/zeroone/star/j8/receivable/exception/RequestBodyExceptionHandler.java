package com.zeroone.star.j8.receivable.exception;

import com.zeroone.star.project.enums.ResultStatus;
import com.zeroone.star.project.vo.JsonVO;
import lombok.extern.slf4j.Slf4j;
import org.springframework.core.Ordered;
import org.springframework.core.annotation.Order;
import org.springframework.http.converter.HttpMessageNotReadableException;
import org.springframework.web.bind.annotation.ExceptionHandler;
import org.springframework.web.bind.annotation.RestControllerAdvice;

/**
 * <p>
 * 描述：请求体解析异常处理，只作用于应收服务的控制器
 * </p>
 * <p>JSON 结构不合法、字段类型对不上（例如数组字段传成单独数字）时，
 * 公共模块的兜底处理器会统一回成 9994「服务器错误」，把真正的报文原因埋在 data 里。
 * 这里在本模块内优先拦截，改成 9995 上传参数异常并给出可读原因，
 * 不改动公共模块的全局配置</p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author Featherwit022
 * @version 1.0.0
 */
@Slf4j
@Order(Ordered.HIGHEST_PRECEDENCE)
@RestControllerAdvice
public class RequestBodyExceptionHandler {

    /**
     * 报文解析失败：字段类型不匹配、JSON 语法错误、日期格式不认识等
     *
     * @param e 解析异常
     * @return 9995 与可读原因
     */
    @ExceptionHandler(HttpMessageNotReadableException.class)
    public JsonVO<Void> handleNotReadable(HttpMessageNotReadableException e) {
        Throwable cause = e.getMostSpecificCause();
        String message = cause == null || cause.getMessage() == null
                ? "请求体JSON解析失败" : cause.getMessage();
        // Jackson 原始报错带位置信息且可能多行，只取第一行，避免刷屏
        int lineBreak = message.indexOf('\n');
        if (lineBreak > 0) {
            message = message.substring(0, lineBreak);
        }
        log.warn("请求体解析失败：{}", message);
        return JsonVO.<Void>create(null, ResultStatus.PARAMS_INVALID.getCode(),
                "请求体格式错误：" + message);
    }
}
