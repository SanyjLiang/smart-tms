package com.zeroone.star.project.vo.j10.statistics;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.time.LocalDateTime;
import lombok.Data;
import org.apache.fesod.sheet.annotation.ExcelProperty;
import org.apache.fesod.sheet.annotation.format.DateTimeFormat;
import org.apache.fesod.sheet.annotation.write.style.ColumnWidth;
import org.apache.fesod.sheet.annotation.write.style.ContentRowHeight;
import org.apache.fesod.sheet.annotation.write.style.HeadRowHeight;

/** 运单利润导出模型，补充序号并将状态枚举翻译为中文。@author RecursiveEcho */
@Data
@HeadRowHeight(24)
@ContentRowHeight(20)
@ColumnWidth(16)
public class WaybillCostDetailExcelVO {
    @ExcelProperty(value = "序号", index = 0)
    @ColumnWidth(8)
    private Integer index;

    @ExcelProperty(value = "结算单位", index = 1)
    @ColumnWidth(24)
    private String enterpriseName;

    @ExcelProperty(value = "货主简称", index = 2)
    @ColumnWidth(18)
    private String shortName;

    @ExcelProperty(value = "订单号", index = 3)
    @ColumnWidth(24)
    private String orderNo;

    @ExcelProperty(value = "运单号", index = 4)
    @ColumnWidth(24)
    private String waybillNumber;

    @ExcelProperty(value = "业务类型", index = 5)
    private String containerBusinessTypeName;

    @ExcelProperty(value = "运输方式", index = 6)
    private String transportModeName;

    @ExcelProperty(value = "业务时间", index = 7)
    @DateTimeFormat("yyyy-MM")
    private LocalDate businessDate;

    @ExcelProperty(value = "装/卸货时间", index = 8)
    @DateTimeFormat("yyyy-MM-dd HH:mm:ss")
    @ColumnWidth(24)
    private LocalDateTime loadTime;

    @ExcelProperty(value = "创建时间", index = 9)
    @DateTimeFormat("yyyy-MM-dd HH:mm:ss")
    @ColumnWidth(24)
    private LocalDateTime createTime;

    @ExcelProperty(value = "支付状态", index = 10)
    private String payStatusDesc;

    @ExcelProperty(value = "提箱地", index = 11)
    @ColumnWidth(24)
    private String containerLocation;

    @ExcelProperty(value = "装货地", index = 12)
    @ColumnWidth(24)
    private String placingLocation;

    @ExcelProperty(value = "卸货地", index = 13)
    @ColumnWidth(24)
    private String unloadingLocation;

    @ExcelProperty(value = "落箱地", index = 14)
    @ColumnWidth(24)
    private String returnContainerLocation;

    @ExcelProperty(value = "柜型", index = 15)
    private String cabinetName;

    @ExcelProperty(value = "重量（kg）", index = 16)
    private BigDecimal totalWeight;

    @ExcelProperty(value = "发货时间", index = 17)
    @DateTimeFormat("yyyy-MM-dd HH:mm:ss")
    @ColumnWidth(24)
    private LocalDateTime deliverGoodsTime;

    @ExcelProperty(value = "收货时间", index = 18)
    @DateTimeFormat("yyyy-MM-dd HH:mm:ss")
    @ColumnWidth(24)
    private LocalDateTime receiveGoodsTime;

    @ExcelProperty(value = "车牌号", index = 19)
    private String vehicleNumber;

    @ExcelProperty(value = "司机姓名", index = 20)
    private String driverName;

    @ExcelProperty(value = "箱号", index = 21)
    @ColumnWidth(18)
    private String containerNumber;

    @ExcelProperty(value = "铅封号", index = 22)
    @ColumnWidth(18)
    private String leadSealNumber;

    @ExcelProperty(value = "订单备注", index = 23)
    @ColumnWidth(26)
    private String orderRemark;

    @ExcelProperty(value = "结算方式", index = 24)
    private String settleModeDesc;

    @ExcelProperty(value = "结算类型", index = 25)
    private String settleTypeDesc;

    @ExcelProperty(value = "税金", index = 26)
    private BigDecimal taxAmount;

    @ExcelProperty(value = "利润", index = 27)
    private BigDecimal profitAmount;

    @ExcelProperty(value = "应付总额", index = 28)
    private BigDecimal payableAmount;

    @ExcelProperty(value = "合同号", index = 29)
    @ColumnWidth(22)
    private String contractCode;

    @ExcelProperty(value = "业务", index = 30)
    private String shipperManagerName;

    @ExcelProperty(value = "调度", index = 31)
    private String scheduleName;

    @ExcelProperty(value = "客服", index = 32)
    private String orderCreateUserName;

}
