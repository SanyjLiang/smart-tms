package com.zeroone.star.project.vo.j3.businesstype;

import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

import java.io.Serializable;

/**
 * <p>
 * 描述：业务类型名称显示对象，供下游下拉选择使用
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author j3
 * @since 2026-11-23
 */
@Data
@Schema(description = "业务类型名称显示对象")
public class BusinessTypeNameVO implements Serializable {

    private static final long serialVersionUID = 1L;

    @Schema(description = "业务类型ID", example = "1")
    private Long businessTypeId;

    @Schema(description = "业务类型名称", example = "出口海运")
    private String businessTypeName;

    @Schema(description = "业务代码", example = "EXPORT_SEA")
    private String businessTypeCode;
}
