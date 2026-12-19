package com.zeroone.star.oilcard.entity;

import lombok.Data;
import org.apache.fesod.sheet.annotation.ExcelProperty;

@Data
public class EtcExcelImportForm {

    @ExcelProperty(value = "ETC卡号", index = 0)
    private String etcNo;

    @ExcelProperty(value = "密码", index = 1)
    private String password;

    @ExcelProperty(value = "持卡司机", index = 2)
    private String driverName;

    @ExcelProperty(value = "持卡司机手机号", index = 3)
    private String driverTelephone;

    @ExcelProperty(value = "持卡车辆", index = 4)
    private String vehicleNumber;

    @ExcelProperty(value = "状态", index = 5)
    private String disabledFlag;

    @ExcelProperty(value = "备注", index = 6)
    private String remark;


}