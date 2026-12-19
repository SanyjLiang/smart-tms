package com.zeroone.star.project.query.j5.ap.straw;

import com.fasterxml.jackson.annotation.JsonFormat;
import com.zeroone.star.project.query.PageQuery;
import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;
import org.springframework.format.annotation.DateTimeFormat;

import java.util.Date;
import java.util.List;

/**
 * <p>
 * 描述：导出订单所需的分页查询条件
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author StrawBery
 * @version 1.0.0
 */


@Data
public class OrderQuery extends PageQuery {
    @Schema(description = "关键字(付款单号/运单号/箱号/备注)", example = "TFK202611160002")
    private String keyword;

    @Schema(description = "订单类型", example = "1")
    private Integer orderType;

    @Schema(description = "付款单状态", example = "20")
    private Integer payOrderStatus;

    @Schema(description = "是否核销", example = "false")
    private Boolean verificationFlag;

    @Schema(description = "审核状态", example = "3")
    private Integer auditStatus;

    @Schema(description = "是否是我审核", example = "false")
    private Boolean auditByMeFlag;

    @Schema(description = "是否待我审核", example = "false")
    private Boolean waitAuditByMeFlag;

    @Schema(description = "付款单类型", example = "1")
    private Integer payOrderType;

    @Schema(description = "创建人ID", example = "1")
    private Long createUserId;

    @Schema(description = "司机ID", example = "1")
    private Long driverId;

    @Schema(description = "车辆ID", example = "1")
    private Long vehicleId;

    @Schema(description = "车队ID", example = "1")
    private Long fleetId;

    @Schema(description = "货主ID", example = "1")
    private Long shipperId;

    @Schema(description = "运单号列表", example = "['waybillNumber1','waybillNumber2']")
    private List<String> waybillNumbers;

    @Schema(description = "创建开始时间", example = "2026-11-21")
    @JsonFormat(pattern = "yyyy-MM-dd", timezone = "GMT+8")
    @DateTimeFormat(pattern = "yyyy-MM-dd")
    private Date createStartTime;

    @Schema(description = "创建结束时间", example = "2026-12-21")
    @JsonFormat(pattern = "yyyy-MM-dd", timezone = "GMT+8")
    @DateTimeFormat(pattern = "yyyy-MM-dd")
    private Date createEndTime;

    @Schema(description = "支付开始时间", example = "2026-11-21")
    @JsonFormat(pattern = "yyyy-MM-dd", timezone = "GMT+8")
    @DateTimeFormat(pattern = "yyyy-MM-dd")
    private Date payStartTime;

    @Schema(description = "支付结束时间", example = "2026-12-21")
    @JsonFormat(pattern = "yyyy-MM-dd", timezone = "GMT+8")
    @DateTimeFormat(pattern = "yyyy-MM-dd")
    private Date payEndTime;
}
