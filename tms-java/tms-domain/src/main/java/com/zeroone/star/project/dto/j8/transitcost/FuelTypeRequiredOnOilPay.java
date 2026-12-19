package com.zeroone.star.project.dto.j8.transitcost;

import jakarta.validation.Constraint;
import jakarta.validation.Payload;

import java.lang.annotation.Documented;
import java.lang.annotation.ElementType;
import java.lang.annotation.Retention;
import java.lang.annotation.RetentionPolicy;
import java.lang.annotation.Target;

/**
 * <p>
 * 描述：油费支出（moduleType=4）的燃料类型必填校验
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author 七洛1037
 * @version 1.0.0
 */
@Documented
@Target(ElementType.TYPE)
@Retention(RetentionPolicy.RUNTIME)
@Constraint(validatedBy = FuelTypeRequiredOnOilPayValidator.class)
public @interface FuelTypeRequiredOnOilPay {

    /**
     * 校验失败提示信息
     */
    String message() default "油费支出（moduleType=4）的燃料类型不能为空";

    /**
     * 校验分组
     */
    Class<?>[] groups() default {};

    /**
     * 校验负载
     */
    Class<? extends Payload>[] payload() default {};
}
