package com.zeroone.star.oilcard.service;

public interface OilCardAccess {
    Operator currentOperator();

    record Operator(long enterpriseId, long userId, String userName) {}
}