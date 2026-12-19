package com.zeroone.star.bizoffice.annotation;

import java.lang.annotation.Documented;
import java.lang.annotation.ElementType;
import java.lang.annotation.Retention;
import java.lang.annotation.RetentionPolicy;
import java.lang.annotation.Target;

/**
 * <p>
 * 描述：操作日志注解，标注在 Controller 方法上，由切面统一写入系统日志服务的操作日志
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author william
 * @version 1.0.0
 */
@Target(ElementType.METHOD)
@Retention(RetentionPolicy.RUNTIME)
@Documented
public @interface OperateLog {

    /**
     * 操作模块，对应操作日志的 module 字段，长度不能超过50
     * @return 操作模块名称
     */
    String module();

    /**
     * 操作内容，对应操作日志的 content 字段，可留空
     * @return 操作内容描述
     */
    String content() default "";
}
