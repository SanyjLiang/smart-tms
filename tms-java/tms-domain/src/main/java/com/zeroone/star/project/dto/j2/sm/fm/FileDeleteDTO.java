package com.zeroone.star.project.dto.j2.sm.fm;

import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.NotNull;
import lombok.AllArgsConstructor;
import lombok.Data;
import lombok.NoArgsConstructor;

/**
 * 删除文件请求参数
 */
@Schema(description = "文件删除上传数据对象")
@Data
@AllArgsConstructor
@NoArgsConstructor
public class FileDeleteDTO {
    /**
     * 文件编号，主键，不会发生变化
     */
    @Schema(description = "文件编号", example = "1", requiredMode = Schema.RequiredMode.REQUIRED)
    @NotNull
    private Long fileId;
}
