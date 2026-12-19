package com.zeroone.star.project.dto.j2.sl.cl;

import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.*;
import lombok.Data;
import org.springframework.format.annotation.DateTimeFormat;

import java.time.LocalDate;

/**
 * <p>描述：新增更新日志传输对象</p>
 *
 * @author 你的名字
 * @version 1.0.0
 */
@Data
@Schema(description = "新增更新日志")
public class ChangeLogAddDTO {

    @Schema(description = "版本号", example = "v1.2.0")
    @NotBlank(message = "版本号不能为空")
    @Size(max = 255, message = "版本号长度不能超过255")
    private String version;

    @Schema(description = "更新类型：1-特大版本功能更新，2-功能更新，3-bug修复", example = "2")
    @NotNull(message = "更新类型不能为空")
    @Min(value = 1, message = "更新类型只能是1、2、3")
    @Max(value = 3, message = "更新类型只能是1、2、3")
    private Integer type;

    @Schema(description = "发布人", example = "张三")
    @NotBlank(message = "发布人不能为空")
    @Size(max = 255, message = "发布人长度不能超过255")
    private String publishAuthor;

    @Schema(description = "发布日期", example = "2026-11-20")
    @NotNull(message = "发布日期不能为空")
    @DateTimeFormat(pattern = "yyyy-MM-dd")
    @PastOrPresent(message = "发布日期不能晚于今天")
    private LocalDate publicDate;

    @Schema(description = "更新内容", example = "1. 新增运单导出；2. 修复登录超时问题")
    @NotBlank(message = "更新内容不能为空")
    private String content;

    @Schema(description = "跳转链接", example = "https://example.com/changelog/1")
    private String link;
}
