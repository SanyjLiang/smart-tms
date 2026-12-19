package com.zeroone.star.project.dto.j7.maintain;

import io.swagger.v3.oas.annotations.media.Schema;
import lombok.AllArgsConstructor;
import lombok.Data;
import lombok.NoArgsConstructor;

/**
 * 新增维修地点的DTO
 */
@Data
@AllArgsConstructor
@NoArgsConstructor
@Schema(description = "维修地点DTO")
public class repairPlantDTO {
    @Schema(description = "维修工厂ID", example = "1", requiredMode = Schema.RequiredMode.REQUIRED)
    private Long repairPlantId;
    @Schema(description = "维修工厂名称", example = "XX维修工厂", requiredMode = Schema.RequiredMode.REQUIRED)
    private String repairPlantName;
    @Schema(description = "联系人姓名", example = "张三", requiredMode = Schema.RequiredMode.REQUIRED)
    private String contactName;
    @Schema(description = "联系电话", example = "13800138000", requiredMode = Schema.RequiredMode.REQUIRED)
    private String contactPhone;
    @Schema(description = "地址区域", example = "集美区", requiredMode = Schema.RequiredMode.REQUIRED)
    private String addressArea;
    @Schema(description = "详细地址", example = "XX街道XX号", requiredMode = Schema.RequiredMode.REQUIRED)
    private String addressDetail;
}
