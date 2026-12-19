package com.zeroone.star.project.vo.j9.waybill;

import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

import java.io.Serializable;
import java.util.List;

/**
 * <p>
 * 运单路线信息显示对象
 * 用于修改运单路线表单回显：运单ID、运输距离、路线地点列表
 * </p>
 *
 * @author mie
 * @since 2026-11-21
 */
@Data
@Schema(description = "运单路线信息")
public class WaybillPathInfoVO implements Serializable {

    private static final long serialVersionUID = 1L;

    /**
     * 运单ID
     */
    @Schema(description = "运单ID", example = "1")
    private Long waybillId;

    /**
     * 运输距离（公里）
     */
    @Schema(description = "运输距离（公里）", example = "150")
    private Long distance;

    /**
     * 路线地点列表
     */
    @Schema(description = "路线地点列表")
    private List<WaybillPathVO> pathList;
}
