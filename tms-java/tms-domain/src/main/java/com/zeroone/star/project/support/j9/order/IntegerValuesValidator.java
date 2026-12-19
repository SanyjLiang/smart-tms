package com.zeroone.star.project.support.j9.order;

import jakarta.validation.ConstraintValidator;
import jakarta.validation.ConstraintValidatorContext;
import java.util.Arrays;

/** 根据声明的整数集合检查业务编码，不查询数据库。 */
public class IntegerValuesValidator implements ConstraintValidator<IntegerValues, Integer> {
    private int[] allowed;

    @Override
    public void initialize(IntegerValues annotation) {
        allowed = annotation.value();
    }

    @Override
    public boolean isValid(Integer value, ConstraintValidatorContext context) {
        return value == null || Arrays.stream(allowed).anyMatch(item -> item == value);
    }
}
