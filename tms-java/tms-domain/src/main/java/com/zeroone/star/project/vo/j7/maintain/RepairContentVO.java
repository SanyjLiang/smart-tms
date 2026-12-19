package com.zeroone.star.project.vo.j7.maintain;

import com.fasterxml.jackson.databind.annotation.JsonSerialize;
import com.fasterxml.jackson.databind.ser.std.ToStringSerializer;
import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

import java.io.Serializable;
import java.math.BigDecimal;

/**
 * <p>
 * 描述：维修内容展示对象
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author 啵挨白
 * @version 1.0.0
 */
@Data
@Schema(description = "维修内容展示对象")
public class RepairContentVO implements Serializable {

    private static final long serialVersionUID = 1L;

    @Schema(description = "维修内容表ID", example = "1")
    @JsonSerialize(using = ToStringSerializer.class)
    private Long repairContentId;

    @Schema(description = "维修表ID", example = "1")
    @JsonSerialize(using = ToStringSerializer.class)
    private Long repairId;

    @Schema(description = "维修内容", example = "补胎")
    private String repairContent;

    @Schema(description = "维修费用", example = "20.00")
    private BigDecimal repairAmount;
}
