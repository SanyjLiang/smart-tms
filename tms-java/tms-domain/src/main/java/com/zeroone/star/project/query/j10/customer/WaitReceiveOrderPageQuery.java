package com.zeroone.star.project.query.j10.customer;

import com.fasterxml.jackson.annotation.JsonFormat;
import com.zeroone.star.project.query.PageQuery;
import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;
import org.springframework.format.annotation.DateTimeFormat;

import java.time.LocalDate;
import java.util.List;

/**
 * 待收款订单分页查询Query
 */
@Data
@Schema(description = "待收款订单分页查询Query")
public class WaitReceiveOrderPageQuery extends PageQuery {

    @Schema(description = "货主/收款单号", example = "张三/SK202603280003")
    private String keyWords;

    @Schema(description = "有效期开始时间", example = "2026-01-01")
    @JsonFormat(pattern = "yyyy-MM-dd", timezone = "GMT+8")
    @DateTimeFormat(pattern = "yyyy-MM-dd")
    private LocalDate startDate;

    @Schema(description = "有效期结束时间", example = "2026-12-01")
    @JsonFormat(pattern = "yyyy-MM-dd", timezone = "GMT+8")
    @DateTimeFormat(pattern = "yyyy-MM-dd")
    private LocalDate endDate;

    @Schema(description = "销售人ID列表", examples = {"1", "2", "3"})
    private List<Long> saleIdList;

    @Schema(description = "是否存在待核销数据", example = "false")
    private Boolean existWaitVerificationFlag;

    @Schema(description = "货主销售类型", hidden = true)
    private Integer shipperSaleType;

    @Schema(description = "核算状态", hidden = true)
    private Integer checkStatus;

    @Schema(description = "开票状态", hidden = true)
    private List<Integer> invoiceStatusList;

    @Schema(description = "订单所属公司", hidden = true)
    private Long enterpriseId;
}
