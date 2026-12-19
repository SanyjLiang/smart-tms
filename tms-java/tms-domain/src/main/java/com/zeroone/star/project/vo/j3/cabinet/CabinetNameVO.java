package com.zeroone.star.project.vo.j3.cabinet;

import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

import java.io.Serial;
import java.io.Serializable;

/**
 * <p>
 * 描述：柜型名称显示对象，供下游下拉选择使用
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author j3
 * @since 2026-11-23
 */
@Data
@Schema(description = "柜型名称显示对象")
public class CabinetNameVO implements Serializable {

    @Serial
    private static final long serialVersionUID = 1L;

    @Schema(description = "柜型ID", example = "1")
    private Long cabinetId;

    @Schema(description = "柜型名称", example = "40HQ")
    private String cabinetName;
}
