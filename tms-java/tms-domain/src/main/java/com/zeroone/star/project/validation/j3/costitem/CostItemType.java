package com.zeroone.star.project.validation.j3.costitem;

import jakarta.validation.Constraint;
import jakarta.validation.ConstraintValidator;
import jakarta.validation.ConstraintValidatorContext;
import jakarta.validation.Payload;

import java.lang.annotation.Documented;
import java.lang.annotation.ElementType;
import java.lang.annotation.Retention;
import java.lang.annotation.RetentionPolicy;
import java.lang.annotation.Target;
import java.util.Set;

/**
 * 费用项目类型取值校验。
 */
@Documented
@Constraint(validatedBy = CostItemType.Validator.class)
@Target({
        ElementType.FIELD,
        ElementType.PARAMETER,
        ElementType.ANNOTATION_TYPE
})
@Retention(RetentionPolicy.RUNTIME)
public @interface CostItemType {

    String message() default "费用类型仅支持1或50";

    Class<?>[] groups() default {};

    Class<? extends Payload>[] payload() default {};

    /**
     * 费用类型允许值校验器。
     */
    class Validator implements ConstraintValidator<CostItemType, Integer> {

        private static final Set<Integer> SUPPORTED_TYPES = Set.of(1, 50);

        @Override
        public boolean isValid(Integer value, ConstraintValidatorContext context) {
            return value == null || SUPPORTED_TYPES.contains(value);
        }
    }
}
