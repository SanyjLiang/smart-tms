package com.zeroone.star.project.dto.j9.order;

import io.swagger.v3.oas.annotations.media.Schema;
import java.math.BigDecimal;
import lombok.Data;
import org.apache.fesod.sheet.annotation.ExcelProperty;

/**
 * 订单Excel行模型，导入与导出共用。
 *
 * <p>列顺序即导出表头顺序；导入时按表头名称匹配，时间列统一使用 yyyy-MM-dd HH:mm:ss。
 * 导入按货主名称匹配货主，匹配不到的行计入失败明细。</p>
 *
 * @author j9
 */
@Data
@Schema(description = "订单Excel行模型，导入导出共用")
public class OrderExcelRowDTO {

    /** 订单编号。 */
    @ExcelProperty("订单编号")
    @Schema(description = "订单编号；导入时留空由后端生成", example = "TDD202611200001")
    private String orderNo;

    /** 货主名称。 */
    @ExcelProperty("货主名称")
    @Schema(description = "货主名称；导入时按名称匹配货主", example = "易运科技有限公司")
    private String consignor;

    /** 调度员。 */
    @ExcelProperty("调度员")
    @Schema(description = "调度员姓名；导入时按姓名匹配", example = "张三")
    private String scheduleName;

    /** 订单状态名称。 */
    @ExcelProperty("订单状态")
    @Schema(description = "订单状态名称", example = "运输中")
    private String statusName;

    /** 运输类型名称。 */
    @ExcelProperty("运输类型")
    @Schema(description = "运输类型名称", example = "集装箱运输")
    private String businessTypeName;

    /** 提箱地点。 */
    @ExcelProperty("提箱地点")
    @Schema(description = "提箱地点", example = "郑州陆港")
    private String containerLocation;

    /** 装货地点。 */
    @ExcelProperty("装货地点")
    @Schema(description = "装货地点", example = "郑州仓库")
    private String placingLocation;

    /** 卸货地点。 */
    @ExcelProperty("卸货地点")
    @Schema(description = "卸货地点", example = "西安仓库")
    private String unloadingLocation;

    /** 还箱地点。 */
    @ExcelProperty("还箱地点")
    @Schema(description = "还箱地点", example = "西安陆港")
    private String returnContainerLocation;

    /** 装货时间。 */
    @ExcelProperty("装货时间")
    @Schema(description = "装货时间，格式 yyyy-MM-dd HH:mm:ss", example = "2026-11-20 09:00:00")
    private String loadTime;

    /** 卸货时间。 */
    @ExcelProperty("卸货时间")
    @Schema(description = "卸货时间，格式 yyyy-MM-dd HH:mm:ss", example = "2026-11-20 18:00:00")
    private String unloadTime;

    /** 单趟应收运价。 */
    @ExcelProperty("单趟应收")
    @Schema(description = "单趟应收运价，单位元", example = "3600.00")
    private BigDecimal singleTripReceiveAmount;

    /** 单趟应付运价。 */
    @ExcelProperty("单趟应付")
    @Schema(description = "单趟应付运价，单位元", example = "2800.00")
    private BigDecimal singleTripFreightAmount;

    /** 客户联系人。 */
    @ExcelProperty("客户联系人")
    @Schema(description = "客户联系人", example = "李四")
    private String shipperContact;

    /** 客户订单号。 */
    @ExcelProperty("客户订单号")
    @Schema(description = "客户订单号", example = "KH202611200001")
    private String shipperOrderNumber;

    /** 创建人。 */
    @ExcelProperty("创建人")
    @Schema(description = "创建人", example = "张三")
    private String createUserName;

    /** 创建时间。 */
    @ExcelProperty("创建时间")
    @Schema(description = "创建时间，格式 yyyy-MM-dd HH:mm:ss", example = "2026-11-20 08:30:00")
    private String createTime;
}
