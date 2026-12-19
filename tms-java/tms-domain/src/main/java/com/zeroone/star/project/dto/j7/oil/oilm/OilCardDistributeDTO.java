package com.zeroone.star.project.dto.j7.oil.oilm;

import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

import java.io.Serializable;
import java.math.BigDecimal;

/**
 * <p>
 * 描述：主卡向副卡分配金额数据对象
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author j7组
 * @version 1.0.0
 */
@Data
@Schema(description = "主卡向副卡分配金额数据对象")
public class OilCardDistributeDTO implements Serializable {

    private static final long serialVersionUID = 1L;

    @Schema(description = "副卡id", example = "2", requiredMode = Schema.RequiredMode.REQUIRED)
    private Long oilCardId;

    @Schema(description = "分配金额（最多2位小数，必须大于0）", example = "100.00", requiredMode = Schema.RequiredMode.REQUIRED)
    private BigDecimal changeAmount;

    @Schema(description = "备注（最多200字符）", example="加油分配")
    private String remark;
}
