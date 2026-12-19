package com.zeroone.star.j8.receivable.entity;

import lombok.Getter;
import lombok.Setter;

@Getter
@Setter
public class RocOrderRow extends ReceiveOrder {
    private String shortName;
    private String consignor;
    private String invoiceName;
}
