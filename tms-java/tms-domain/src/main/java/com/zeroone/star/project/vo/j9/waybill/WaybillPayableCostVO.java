package com.zeroone.star.project.vo.j9.waybill;

import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

import java.math.BigDecimal;
import java.util.List;

/** 运单详细页面的应付费用信息 */
@Data
@Schema(description = "运单应付费用信息")
public class WaybillPayableCostVO {

    @Schema(description = "运单应付费用明细ID", example = "2001")
    private Long waybillCostId;

    @Schema(description = "费用项ID", example = "1")
    private Long costItemId;

    @Schema(description = "费用类型", example = "1")
    private Integer costItemType;

    @Schema(description = "费用项分类")
    private Integer costItemCategory;

    @Schema(description = "费用名称", example = "现金")
    private String costItemName;

    @Schema(description = "应付金额", example = "8000.0000")
    private BigDecimal costAmount;

    @Schema(description = "已支付金额", example = "0.0000")
    private BigDecimal paidCostAmount;

    @Schema(description = "备注")
    private String remark;

    // ============ 以下为前端费用表格展示字段（2026-11-28 前端反馈补充）============

    @Schema(description = "货物类型")
    private String goodsType;

    @Schema(description = "货物名称")
    private String goodsName;

    @Schema(description = "货物单位（字典编码）")
    private Integer goodsUnit;

    @Schema(description = "货物量")
    private BigDecimal goodsQuantity;

    @Schema(description = "模块类型（1现金申请 2油卡充值 3现金支出 4油费支出 5ETC支出 6尿素支出）")
    private Integer moduleType;

    @Schema(description = "凭证附件")
    private List<WaybillAttachmentVO> attachment;

    @Schema(description = "运单状态（10待接单 20运输中 30运输完成 50作废）")
    private Integer waybillStatus;

    @Schema(description = "加油升数")
    private BigDecimal oilConsumption;

}
