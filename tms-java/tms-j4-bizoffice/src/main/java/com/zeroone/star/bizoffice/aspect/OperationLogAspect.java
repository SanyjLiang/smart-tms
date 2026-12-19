package com.zeroone.star.bizoffice.aspect;

import com.zeroone.star.bizoffice.annotation.OperateLog;
import com.zeroone.star.bizoffice.service.log.OperationLogRecorder;
import com.zeroone.star.project.enums.ResultStatus;
import com.zeroone.star.project.vo.JsonVO;
import lombok.RequiredArgsConstructor;
import lombok.extern.slf4j.Slf4j;
import org.aspectj.lang.ProceedingJoinPoint;
import org.aspectj.lang.annotation.Around;
import org.aspectj.lang.annotation.Aspect;
import org.aspectj.lang.reflect.MethodSignature;
import org.springframework.aop.support.AopUtils;
import org.springframework.core.annotation.AnnotationUtils;
import org.springframework.stereotype.Component;
import org.springframework.util.StringUtils;

import java.lang.reflect.Method;

/**
 * <p>
 * 描述：操作日志切面，环绕标注了 OperateLog 注解的接口方法，按返回结果写入成功或失败日志
 * </p>
 * <p>说明：日志写入失败不影响接口返回，异常仍按原样抛出</p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author william
 * @version 1.0.0
 */
@Slf4j
@Aspect
@Component
@RequiredArgsConstructor
public class OperationLogAspect {

    /**
     * 接口返回失败但未携带提示时的默认失败原因
     */
    private static final String DEFAULT_FAIL_REASON = "接口返回失败";

    private final OperationLogRecorder operationLogRecorder;

    /**
     * 环绕通知：记录接口操作结果
     * @param joinPoint 连接点
     * @return 接口原始返回值
     * @throws Throwable 接口原始异常
     */
    @Around("@annotation(com.zeroone.star.bizoffice.annotation.OperateLog)")
    public Object around(ProceedingJoinPoint joinPoint) throws Throwable {
        OperateLog operateLog = resolveAnnotation(joinPoint);
        if (operateLog == null) {
            return joinPoint.proceed();
        }

        Object result;
        try {
            result = joinPoint.proceed();
        } catch (Throwable throwable) {
            // 先记录失败日志，再把原异常抛出，保持接口原有错误响应不变
            operationLogRecorder.recordFail(operateLog.module(), operateLog.content(), throwable.getMessage());
            throw throwable;
        }

        if (isSuccessResult(result)) {
            operationLogRecorder.recordSuccess(operateLog.module(), operateLog.content());
        } else {
            operationLogRecorder.recordFail(operateLog.module(), operateLog.content(), resolveFailReason(result));
        }
        return result;
    }

    /**
     * 解析方法上的操作日志注解
     * @param joinPoint 连接点
     * @return 操作日志注解，未标注时返回null
     */
    private OperateLog resolveAnnotation(ProceedingJoinPoint joinPoint) {
        MethodSignature signature = (MethodSignature) joinPoint.getSignature();
        Method method = AopUtils.getMostSpecificMethod(signature.getMethod(), joinPoint.getTarget().getClass());
        return AnnotationUtils.findAnnotation(method, OperateLog.class);
    }

    /**
     * 判断接口是否成功：返回 JsonVO 时以响应码为准，其他返回值视为成功
     * @param result 接口返回值
     * @return 是否成功
     */
    private boolean isSuccessResult(Object result) {
        if (result instanceof JsonVO<?> jsonVO) {
            return jsonVO.getCode() != null && jsonVO.getCode() == ResultStatus.SUCCESS.getCode();
        }
        return true;
    }

    /**
     * 从返回值中解析失败原因
     * @param result 接口返回值
     * @return 失败原因
     */
    private String resolveFailReason(Object result) {
        if (result instanceof JsonVO<?> jsonVO && StringUtils.hasText(jsonVO.getMessage())) {
            return jsonVO.getMessage();
        }
        return DEFAULT_FAIL_REASON;
    }
}
