package com.zeroone.star.project.dto.j8.transitcost;

import com.zeroone.star.project.dto.FileDTO;
import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.NotNull;
import lombok.Data;

import java.math.BigDecimal;
import java.util.List;

/**
 * <p>
 * 描述：费用审核 新增/修改入参
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author 七洛1037
 * @version 1.0.0
 */
@Data
@Schema(description = "费用审核 新增/修改入参")
@FuelTypeRequiredOnOilPay
public class CostAuditDTO {

    @Schema(description = "费用列表ID，新增时不传，修改时必传", defaultValue = "")
    private Long tabulationId;

    @Schema(description = "自有车模块类型：1现金申请 2油卡充值 3现金支出 4油费支出 5ETC支出 6尿素支出", defaultValue = "3")
    @NotNull(message = "模块类型不能为空")
    private Integer moduleType;

    @Schema(description = "费用项ID（自有车费用分类，出车款/油卡充值可不传）", defaultValue = "1")
    private Long categoryId;

    @Schema(description = "金额", defaultValue = "100.00")
    @NotNull(message = "金额不能为空")
    private BigDecimal amount;

    @Schema(description = "运单ID，不关联运单时不传（散账，事后可关联）", defaultValue = "1")
    private Long waybillId;

    @Schema(description = "车辆ID", defaultValue = "1")
    @NotNull(message = "车辆不能为空")
    private Long vehicleId;

    @Schema(description = "司机ID", defaultValue = "1")
    @NotNull(message = "司机不能为空")
    private Long driverId;

    @Schema(description = "支付方式：1现金 2油卡 3ETC卡", defaultValue = "1")
    private Integer payMode;

    @Schema(description = "燃料类型（moduleType=4 油费支出时必填）", defaultValue = "0")
    private Long fuelType;

    @Schema(description = "加油升数（仅油费支出需要）", defaultValue = "50.00")
    private BigDecimal oilConsumption;

    @Schema(description = "油卡ID（油卡充值必填；油费/尿素油卡支付时填写）", defaultValue = "")
    private Long oilCardId;

    @Schema(description = "费用日期（对齐上报时间）", type = "string", format = "date-time", defaultValue = "2026-11-19 10:00:00")
    private String createTime;

    @Schema(description = "凭证附件数组（先调 /support/file/upload 上传；落库取第一个文件的 url）",
            example = "[{\"url\":\"group1/M00/00/00/demo.jpg\",\"name\":\"凭证.jpg\",\"size\":102400}]")
    private List<FileDTO> attachment;

    @Schema(description = "备注", defaultValue = "")
    private String remark;
}
