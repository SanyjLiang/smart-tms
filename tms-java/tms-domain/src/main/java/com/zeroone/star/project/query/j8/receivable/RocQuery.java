package com.zeroone.star.project.query.j8.receivable;


import com.fasterxml.jackson.annotation.JsonFormat;
import com.zeroone.star.project.query.PageQuery;
import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.Max;
import jakarta.validation.constraints.Min;
import jakarta.validation.constraints.Pattern;
import jakarta.validation.constraints.Size;
import lombok.Data;
import lombok.EqualsAndHashCode;
import org.springframework.format.annotation.DateTimeFormat;

import java.util.Date;

/**
 * <p>
 * 描述： 应收核算查询类
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author 影
 * @version 1.0.0
 */

@Schema(description = "应收核算查询类")
@Data
@EqualsAndHashCode(callSuper = true)
public class RocQuery extends PageQuery {

    @Schema(description = "收款单ID（查询详情时必填）", example = "1")
    private Long receiveOrderId;

    @Schema(description = "关键词（收款单号/创建人）", example = "SK202603280003/张三")
    @Size(max = 255)
    private String keyword;

    @Schema(description = "货主", example = "速运科技")
    @Size(max = 50)
    private String shipper;

    @Schema(description = "销售", example = "小李")
    @Size(max = 30)
    private String sales;

    @Schema(description = "客服", example = "小王")
    @Size(max = 30)
    private String customerService;

    @Schema(description = "是否需要开票", example = "0-否 | 1-是")
    @Min(0)
    @Max(1)
    private Byte makeInvoiceFlag;

    @Schema(description = "开票状态（0 已开票、1 待开票、2 部分开票、3 作废）", example = "1")
    @Min(0)
    @Max(3)
    private Integer invoiceStatus;

    @Schema(description = "核算状态（1 待核算、2 已核算）", example = "1")
    @Min(1)
    @Max(2)
    private Integer checkStatus;

    @Schema(description = "作废状态（0 正常、1 已作废），默认查询正常收款单", example = "0")
    @Min(0)
    @Max(1)
    private Integer deletedFlag;

    @Schema(description = "账单月份", example = "2026-11")
    @Pattern(regexp = "[1-9][0-9]{3}-(0[1-9]|1[0-2])", message = "账单月份格式应为 yyyy-MM")
    private String businessMonth;

    @Schema(description = "创建开始时间", example = "2026-03-01")
    @JsonFormat(pattern = "yyyy-MM-dd",timezone = "GMT+8")
    @DateTimeFormat(pattern = "yyyy-MM-dd")
    private Date createTimeStart;

    @Schema(description = "创建结束时间", example = "2026-03-31")
    @JsonFormat(pattern = "yyyy-MM-dd",timezone = "GMT+8")
    @DateTimeFormat(pattern = "yyyy-MM-dd")
    private Date createTimeEnd;

    @Schema(description = "业务开始时间", example = "2026-03-01")
    @JsonFormat(pattern = "yyyy-MM-dd",timezone = "GMT+8")
    @DateTimeFormat(pattern = "yyyy-MM-dd")
    private Date serverTimeStart;

    @Schema(description = "业务结束时间", example = "2026-03-31")
    @JsonFormat(pattern = "yyyy-MM-dd",timezone = "GMT+8")
    @DateTimeFormat(pattern = "yyyy-MM-dd")
    private Date serverTimeEnd;


}
