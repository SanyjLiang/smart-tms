package com.zeroone.star.project.dto.j2.sm.fm;

import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.NotBlank;
import jakarta.validation.constraints.NotNull;
import jakarta.validation.constraints.Size;
import lombok.AllArgsConstructor;
import lombok.Data;
import lombok.NoArgsConstructor;

/**
 * 文件重名命请求参数
 */
@Schema(description = "文件重命名上传数据对象")
@Data
@AllArgsConstructor
@NoArgsConstructor
public class FileRenameDTO {
    /**
     * 文件编号，主键，不会发生变化
     */
    @Schema(description = "文件编号", example = "1", requiredMode = Schema.RequiredMode.REQUIRED)
    @NotNull(message = "文件编号不能为空")
    private Long fileId;

    /**
     * 新文件名
     */
    @Schema(description = "文件新名称", example = "新名称", requiredMode = Schema.RequiredMode.REQUIRED)
    @NotBlank
    @Size(max = 100, message = "文件新名称不能超过100个字符")
    private String newFileName;
}
