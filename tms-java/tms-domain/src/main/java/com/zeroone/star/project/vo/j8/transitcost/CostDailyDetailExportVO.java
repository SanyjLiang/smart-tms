package com.zeroone.star.project.vo.j8.transitcost;

import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;
import org.apache.fesod.sheet.annotation.ExcelProperty;

import java.math.BigDecimal;
/**
 * <p>
 * 描述：成本日报详情导出VO
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author Featheriwit022
 * @version 1.0.0
 */
@Data
@Schema(description = "成本日报详情导出")
public class CostDailyDetailExportVO {

    @ExcelProperty("成本日报ID")
    @Schema(description = "成本日报ID", example = "1")
    private Long costDailyId;

    @ExcelProperty("车牌号")
    @Schema(description = "车牌号", example = "湘A12345")
    private String vehicleNumber;

    @ExcelProperty("日期")
    @Schema(description = "日期", example = "2026-11-18")
    private String dailyDate;

    @ExcelProperty("司机ID")
    @Schema(description = "司机ID", example = "1001")
    private Long driverId;

    @ExcelProperty("费用类型")
    @Schema(description = "费用类型：1-现金申请 2-油卡充值 3-现金支出 4-油费支出 5-ETC支出 6-尿素支出", example = "4")
    private Integer moduleType;

    @ExcelProperty("金额")
    @Schema(description = "金额", example = "500.0000")
    private BigDecimal amount;

    @ExcelProperty("审核状态")
    @Schema(description = "审核状态：0-待审核 1-通过 2-驳回", example = "1")
    private Integer auditStatus;

    @ExcelProperty("审核备注")
    @Schema(description = "审核备注", example = "审核通过")
    private String auditRemark;

    @ExcelProperty("创建人")
    @Schema(description = "创建人", example = "张伟")
    private String createUserName;

    @ExcelProperty("创建时间")
    @Schema(description = "创建时间", example = "2026-11-18 10:00:00")
    private String createTime;
}