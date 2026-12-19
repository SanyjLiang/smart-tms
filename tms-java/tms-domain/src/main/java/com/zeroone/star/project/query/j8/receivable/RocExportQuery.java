package com.zeroone.star.project.query.j8.receivable;


import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

/**
 * <p>
 * 描述： 导出查询类
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author 影
 * @version 1.0.0
 */

@Schema(description = "导出查询类")
@Data
public class RocExportQuery {

    @Schema(description = "运单号", example = "TYD202603280028", requiredMode = Schema.RequiredMode.REQUIRED)
    private Long waybillId;

}
