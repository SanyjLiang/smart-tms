package com.zeroone.star.j8.receivable.entity;

import java.time.LocalDate;

public record RocDateRange(LocalDate createStart, LocalDate createEnd,
                           LocalDate businessStart, LocalDate businessEnd) {}
