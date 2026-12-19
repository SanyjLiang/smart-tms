package com.zeroone.star.oilcard.service.impl;

import lombok.AllArgsConstructor;
import lombok.Getter;
import lombok.NoArgsConstructor;
import lombok.Setter;
import org.apache.fesod.sheet.annotation.ExcelIgnoreUnannotated;
import org.apache.fesod.sheet.annotation.ExcelProperty;

import java.math.BigDecimal;

public final class OilCardExcelRows {

    private OilCardExcelRows() {
    }

    @Getter
    @Setter
    @ExcelIgnoreUnannotated
    public static class ImportRow {
        @ExcelProperty("油卡品牌")
        private String brand;
        @ExcelProperty("密码")
        private String password;
        @ExcelProperty("主卡全称")
        private String masterCardNo;
        @ExcelProperty("副卡全称")
        private String oilCardNo;
        @ExcelProperty("期初余额")
        private BigDecimal beginBalance;
        @ExcelProperty("办卡人")
        private String createUserName;
    }

    @Getter
    @NoArgsConstructor
    @AllArgsConstructor
    @ExcelIgnoreUnannotated
    public static class ExportRow {
        @ExcelProperty("油卡卡号")
        private String oilCardNo;
        @ExcelProperty("主卡卡号")
        private String masterCardNo;
        @ExcelProperty("所属公司")
        private String enterpriseName;
        @ExcelProperty("油卡品牌")
        private String brand;
        @ExcelProperty("油卡类型")
        private String type;
        @ExcelProperty("燃料类型")
        private String fuelType;
        @ExcelProperty("持卡司机")
        private String driverName;
        @ExcelProperty("持卡车")
        private String vehicleNumber;
        @ExcelProperty("领取人")
        private String receiveUserName;
        @ExcelProperty("油卡状态")
        private String status;
        @ExcelProperty("创建人")
        private String createUserName;
        @ExcelProperty("创建时间")
        private String createTime;
        @ExcelProperty("期初余额")
        private BigDecimal beginBalance;
        @ExcelProperty("当前余额")
        private BigDecimal balance;
        @ExcelProperty("待分配金额")
        private BigDecimal preDistributionBalance;
        @ExcelProperty("计划充值金额")
        private BigDecimal preRechargeAmount;
        @ExcelProperty("筛选期间净变动金额")
        private BigDecimal changeBalance;
    }
}
