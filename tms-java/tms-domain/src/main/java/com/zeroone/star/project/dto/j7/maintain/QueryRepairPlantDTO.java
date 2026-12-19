package com.zeroone.star.project.dto.j7.maintain;

import io.swagger.v3.oas.annotations.media.Schema;
import lombok.AllArgsConstructor;
import lombok.Data;
import lombok.NoArgsConstructor;
@Data
@AllArgsConstructor
@NoArgsConstructor
@Schema(description = "分页查询DTO")
public class QueryRepairPlantDTO {
      @Schema(description = "查询关键字")
     private String searchWord;

    @Schema(description = "开始创建时间", example = "2023-07-07 07:07:07", requiredMode = Schema.RequiredMode.REQUIRED)
    private String startDate;

    @Schema(description = "结束创建时间", example = "2023-07-07 07:07:07", requiredMode = Schema.RequiredMode.REQUIRED)
    private String endDate;

    @Schema(description = "禁用状态(0 启用 1禁用)", example = "0", requiredMode = Schema.RequiredMode.REQUIRED)
    private Integer disabledFlag;

    @Schema(description = "第几页", example = "0", requiredMode = Schema.RequiredMode.REQUIRED)
    private Integer pageNum;
    @Schema(description = "每页页数", example = "0", requiredMode = Schema.RequiredMode.REQUIRED)
    private Integer pageSize;
}
