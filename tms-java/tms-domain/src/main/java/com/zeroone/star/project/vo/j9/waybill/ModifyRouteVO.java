package com.zeroone.star.project.vo.j9.waybill;

import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

import java.util.List;

/**
 * 修改路线响应。
 */
@Data
@Schema(description = "修改路线结果")
public class ModifyRouteVO {

    @Schema(description = "运单ID", example = "1", requiredMode = Schema.RequiredMode.REQUIRED)
    private Long waybillId;

    @Schema(description = "路线名称", example = "郑州至洛阳", requiredMode = Schema.RequiredMode.REQUIRED)
    private String routeName;

    @Schema(description = "运输距离，单位公里", example = "150", requiredMode = Schema.RequiredMode.REQUIRED)
    private Long distance;

    @Schema(description = "按运输顺序排列的路线地点", requiredMode = Schema.RequiredMode.REQUIRED)
    private List<WaybillPathVO> pathList;
}
