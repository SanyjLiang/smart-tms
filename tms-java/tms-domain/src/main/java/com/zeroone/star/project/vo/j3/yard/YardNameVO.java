package com.zeroone.star.project.vo.j3.yard;

import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

import java.io.Serializable;

/**
 * <p>
 * 描述：堆场名称显示对象，供下游下拉选择使用
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author j3
 * @since 2026-11-23
 */
@Data
@Schema(description = "堆场名称显示对象")
public class YardNameVO implements Serializable {

    private static final long serialVersionUID = 1L;

    @Schema(description = "堆场ID", example = "1001")
    private Long yardId;

    @Schema(description = "堆场名称", example = "上海洋山堆场")
    private String yardName;

    @Schema(description = "堆场编号", example = "YARD-SH-01")
    private String yardCode;
}
