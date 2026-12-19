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
 * 费用项目分类取值校验。
 */
@Documented
@Constraint(validatedBy = CostItemCategory.Validator.class)
@Target({
        ElementType.FIELD,
        ElementType.PARAMETER,
        ElementType.ANNOTATION_TYPE
})
@Retention(RetentionPolicy.RUNTIME)
public @interface CostItemCategory {

    String message() default "费用分类仅支持1、10、15或100";

    Class<?>[] groups() default {};

    Class<? extends Payload>[] payload() default {};

    /**
     * 费用分类允许值校验器。
     */
    class Validator implements ConstraintValidator<CostItemCategory, Integer> {

        private static final Set<Integer> SUPPORTED_CATEGORIES = Set.of(1, 10, 15, 100);

        @Override
        public boolean isValid(Integer value, ConstraintValidatorContext context) {
            return value == null || SUPPORTED_CATEGORIES.contains(value);
        }
    }
}
