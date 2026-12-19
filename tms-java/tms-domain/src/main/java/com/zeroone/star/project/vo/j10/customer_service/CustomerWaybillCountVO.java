package com.zeroone.star.project.vo.j10.customer_service;

import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

import java.util.List;

/**
 * 客服运单统计VO
 */
@Data
@Schema(description = "客服运单统计VO")
public class CustomerWaybillCountVO {

    @Schema(description = "客服名字", example = "张三")
    private String employeeName;

    @Schema(description = "运输类型", example = "长途回程")
    private String tripType;

    @Schema(description = "运单数量", examples = {"1", "2", "3", "..."})
    private List<Integer> waybillCount;

    @Schema(description = "合计", examples = "10")
    private Integer waybillTotal;
}
