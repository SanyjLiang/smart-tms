package com.zeroone.star.project.vo.j8.transitcost;

import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

import java.math.BigDecimal;

/**
 * <p>
 * 描述：费用审核列表项
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author 七洛1037
 * @version 1.0.0
 */
@Data
@Schema(description = "费用审核列表项")
public class CostAuditVO {

    @Schema(description = "费用列表ID", example = "1")
    private Long tabulationId;

    @Schema(description = "自有车模块类型：1现金申请 2油卡充值 3现金支出 4油费支出 5ETC支出 6尿素支出", example = "3")
    private Integer moduleType;

    @Schema(description = "费用类型：10现金 20油费 30ETC 40尿素", example = "10")
    private Integer costType;

    @Schema(description = "支付方式：1现金 2油卡 3ETC卡", example = "1")
    private Integer payMode;

    @Schema(description = "运单ID（未关联运单时为空）", example = "1")
    private Long waybillId;

    @Schema(description = "运单号（未关联运单时为空）", example = "YD202611190001")
    private String waybillNumber;

    @Schema(description = "车辆ID", example = "1")
    private Long vehicleId;

    @Schema(description = "车牌号", example = "皖A12345")
    private String vehicleNumber;

    @Schema(description = "司机姓名", example = "张三")
    private String driverName;

    @Schema(description = "费用项ID", example = "1")
    private Long categoryId;

    @Schema(description = "费用项名称", example = "过路费")
    private String categoryName;

    @Schema(description = "油卡号（油卡类费用才有）", example = "88886666")
    private String oilCardNo;

    @Schema(description = "金额", example = "100.00")
    private BigDecimal amount;

    @Schema(description = "加油升数（仅油费支出）", example = "50.00")
    private BigDecimal oilConsumption;

    @Schema(description = "凭证附件", example = "https://fastdfs.example.com/group1/cost-voucher.pdf")
    private String attachment;

    @Schema(description = "备注", example = "高速通行费")
    private String remark;

    @Schema(description = "审核状态：1待审核 2审核通过 3审核驳回", example = "1")
    private Integer auditStatus;

    @Schema(description = "审核备注/驳回原因", example = "")
    private String auditRemark;

    @Schema(description = "审核人", example = "财务-李四")
    private String auditUserName;

    @Schema(description = "上报时间", example = "2026-11-19 10:00:00")
    private String createTime;
}
