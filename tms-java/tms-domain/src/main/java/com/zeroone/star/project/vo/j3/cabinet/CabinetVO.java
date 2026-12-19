package com.zeroone.star.project.vo.j3.cabinet;

import com.fasterxml.jackson.annotation.JsonFormat;
import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

import java.io.Serializable;
import java.math.BigDecimal;
import java.time.LocalDateTime;

/**
 * <p>
 * 描述：Cabinet列表显示对象
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author j3
 * @since 2026-11-21
 */
@Data
@Schema(description = "Cabinet列表显示对象")
public class CabinetVO implements Serializable {

    private static final long serialVersionUID = 1L;

    @Schema(description = "柜型ID", example = "1")
    private Long cabinetId;

    @Schema(description = "柜型名称", example = "40HQ")
    private String cabinetName;

    @Schema(description = "柜型皮重（kg）", example = "3800.00")
    private BigDecimal tare;

    @Schema(description = "默认状态（0否 1是）", example = "0")
    private Integer defaultFlag;

    @Schema(description = "禁用状态（0启用 1禁用）", example = "0")
    private Integer disabledFlag;

    @Schema(description = "创建人名称", example = "张明")
    private String createUserName;

    @JsonFormat(pattern = "yyyy-MM-dd HH:mm:ss", timezone = "GMT+8")
    @Schema(description = "创建时间", example = "2026-11-20 10:00:00")
    private LocalDateTime createTime;
}
