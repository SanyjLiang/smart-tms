package com.zeroone.star.sysmanager.handler;

import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.sysmanager.exception.BusinessException;
import lombok.extern.slf4j.Slf4j;
import org.springframework.core.Ordered;
import org.springframework.core.annotation.Order;
import org.springframework.web.bind.annotation.ExceptionHandler;
import org.springframework.web.bind.annotation.RestControllerAdvice;

/**
 * <p>
 * 描述：sysmanager 模块的业务异常处理器
 * </p>
 * 背景：tms-common 不依赖 tms-domain，公共 GlobalExceptionHandler 中无法直接返回 JsonVO，
 * 因此在模块内单独处理 BusinessException，避免破坏模块依赖方向。
 * <p>
 * basePackages 限定只拦截 sysmanager 下的 Controller，不影响其他模块。
 * </p>
 */
@Slf4j
@Order(Ordered.HIGHEST_PRECEDENCE)
@RestControllerAdvice(basePackages = "com.zeroone.star.sysmanager")
public class BusinessExceptionHandler {

    /**
     * 将业务异常转换为统一失败响应
     * @param e 业务异常
     * @return code=9999、message=业务原因、data=null
     */
    @ExceptionHandler(BusinessException.class)
    public JsonVO<Void> handleBusinessException(BusinessException e) {
        // 业务异常属于预期内的失败，warn 级别记录即可，不需要完整堆栈
        log.warn("文件管理业务异常：{}", e.getMessage());
        return JsonVO.fail(e.getMessage());
    }
}
