package com.zeroone.star.project.dto.j2.sm.fm;

import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.NotNull;
import lombok.AllArgsConstructor;
import lombok.Data;
import lombok.NoArgsConstructor;

/**
 * 调整文件目录请求
 */
@Schema(description = "文件移动上传数据对象")
@Data
@AllArgsConstructor
@NoArgsConstructor
public class FileMoveDTO {
    /**
     * 文件编号，主键，不会发生变化
     */
    @Schema(description = "文件编号", example = "1", requiredMode = Schema.RequiredMode.REQUIRED)
    @NotNull
    private Long fileId;

    /**
     * 目标文件分类
     */
    @Schema(description = "目标文件分类", example = "1", requiredMode = Schema.RequiredMode.REQUIRED)
    @NotNull
    private Integer targetFolderType;
}
