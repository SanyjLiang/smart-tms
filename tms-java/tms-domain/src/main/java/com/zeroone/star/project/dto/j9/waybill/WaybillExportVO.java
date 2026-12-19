package com.zeroone.star.project.dto.j9.waybill;

import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;
import org.apache.fesod.sheet.annotation.ExcelProperty;

import java.math.BigDecimal;

/**
 * 运单导出行模型。
 *
 * <p>列顺序即导出表头顺序，与参考系统 SmartTMS 的 WaybillExportVO 对齐；
 * 柜型名称因零壹无柜型表/字典数据，不在导出列内。</p>
 *
 * <p>时间列统一在 Service 层格式化为字符串，避免 Excel 序列化时区问题。</p>
 *
 * @author j9
 */
@Data
@Schema(description = "运单导出行模型")
public class WaybillExportVO {

    @ExcelProperty("运单号")
    @Schema(description = "运单号", example = "TYD202603280038")
    private String waybillNumber;

    @ExcelProperty("订单号")
    @Schema(description = "订单号", example = "TDD202603280016")
    private String orderNo;

    @ExcelProperty("客户订单号")
    @Schema(description = "客户订单号", example = "KH202603280016")
    private String shipperOrderNumber;

    @ExcelProperty("箱号")
    @Schema(description = "箱号")
    private String containerNumber;

    @ExcelProperty("铅封号")
    @Schema(description = "铅封号")
    private String leadSealNumber;

    @ExcelProperty("订单最迟提箱时间")
    @Schema(description = "订单最迟提箱时间，格式 yyyy-MM-dd HH:mm")
    private String latestPackingTime;

    @ExcelProperty("货主")
    @Schema(description = "货主简称", example = "速运科技")
    private String shortName;

    @ExcelProperty("业务时间")
    @Schema(description = "业务时间（账单月份），格式 yyyy-MM")
    private String businessDate;

    @ExcelProperty("结算方式")
    @Schema(description = "结算方式名称：到付/月结")
    private String settleModeDesc;

    @ExcelProperty("结算类型")
    @Schema(description = "结算类型名称：司机/车队")
    private String settleTypeDesc;

    @ExcelProperty("司机")
    @Schema(description = "司机姓名", example = "成昆")
    private String driverName;

    @ExcelProperty("车辆")
    @Schema(description = "车牌号", example = "豫CN478S")
    private String vehicleNumber;

    @ExcelProperty("车队")
    @Schema(description = "车队名称")
    private String fleetName;

    @ExcelProperty("应收金额")
    @Schema(description = "应收总金额", example = "9500.0000")
    private BigDecimal receiveAmount;

    @ExcelProperty("应付金额")
    @Schema(description = "应付总金额", example = "8000.0000")
    private BigDecimal payableAmount;

    @ExcelProperty("税点")
    @Schema(description = "税点", example = "9.0000")
    private BigDecimal taxPoint;

    @ExcelProperty("税金")
    @Schema(description = "税金 = 应收/(100+税点)*税点", example = "784.4000")
    private BigDecimal taxAmount;

    @ExcelProperty("本单利润")
    @Schema(description = "利润金额", example = "715.6000")
    private BigDecimal profitAmount;

    @ExcelProperty("已付金额")
    @Schema(description = "已支付金额", example = "0.0000")
    private BigDecimal paidAmount;

    @ExcelProperty("应收状态")
    @Schema(description = "是否已提交应收核算：已提交/未提交")
    private String submitReceiveDesc;

    @ExcelProperty("应收单号")
    @Schema(description = "应收单号，多个用英文逗号拼接")
    private String receiveOrderNumber;

    @ExcelProperty("装卸货时间")
    @Schema(description = "装卸货时间，格式 yyyy-MM-dd HH:mm")
    private String loadTime;

    @ExcelProperty("提空/提重时间")
    @Schema(description = "发货时间，格式 yyyy-MM-dd HH:mm")
    private String deliverGoodsTime;

    @ExcelProperty("落重/还空时间")
    @Schema(description = "收货时间，格式 yyyy-MM-dd HH:mm")
    private String receiveGoodsTime;

    @ExcelProperty("审核状态")
    @Schema(description = "审核状态名称")
    private String auditStatusDesc;

    @ExcelProperty("运单状态")
    @Schema(description = "运单状态名称")
    private String waybillStatusDesc;

    @ExcelProperty("装箱地点")
    @Schema(description = "装箱地点")
    private String containerLocation;

    @ExcelProperty("装货地点")
    @Schema(description = "装货地点")
    private String placingLocation;

    @ExcelProperty("卸货地点")
    @Schema(description = "卸货地点")
    private String unloadingLocation;

    @ExcelProperty("还箱地点")
    @Schema(description = "还箱地点")
    private String returnContainerLocation;

    @ExcelProperty("所属公司名称")
    @Schema(description = "所属企业名称")
    private String enterpriseName;

    @ExcelProperty("创建人")
    @Schema(description = "运单创建人")
    private String createUserName;

    @ExcelProperty("调度人")
    @Schema(description = "调度员姓名")
    private String scheduleName;

    @ExcelProperty("客服")
    @Schema(description = "客服姓名")
    private String orderCreateUserName;

    @ExcelProperty("创建时间")
    @Schema(description = "创建时间，格式 yyyy-MM-dd HH:mm")
    private String createTime;
}
