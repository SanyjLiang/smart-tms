package com.zeroone.star.project.vo.j9.order;

import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

/**
 * 订单导入失败明细。
 *
 * @author j9
 */
@Data
@Schema(description = "订单导入失败明细")
public class OrderImportFailVO {

    /** Excel中的行号，从1开始（不含表头）。 */
    @Schema(description = "Excel中的行号，从1开始（不含表头）", example = "12")
    private Integer rowNum;

    /** 该行的订单编号，可能为空。 */
    @Schema(description = "该行的订单编号，可能为空", example = "TDD202611200012")
    private String orderNo;

    /** 失败原因。 */
    @Schema(description = "失败原因", example = "货主名称未匹配到企业内货主")
    private String reason;
}
