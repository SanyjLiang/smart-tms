package com.zeroone.star.project.vo.j2.sl.cl;

import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

import java.time.LocalDate;
import java.time.LocalDateTime;

/**
 * <p>描述：更新日志展示对象</p>
 *
 * @author 你的名字
 * @version 1.0.0
 */
@Data
@Schema(description = "更新日志")
public class ChangeLogVO {

    @Schema(description = "更新日志ID", example = "1847362512345678901")
    private Long changeLogId;

    @Schema(description = "版本号", example = "v1.2.0")
    private String version;

    @Schema(description = "更新类型：1-特大版本功能更新，2-功能更新，3-bug修复", example = "2")
    private Integer type;

    @Schema(description = "发布人", example = "张三")
    private String publishAuthor;

    @Schema(description = "发布日期", example = "2026-11-20")
    private LocalDate publicDate;

    @Schema(description = "更新内容", example = "1. 新增运单导出；2. 修复登录超时问题")
    private String content;

    @Schema(description = "跳转链接", example = "https://example.com/changelog/1")
    private String link;

    @Schema(description = "创建时间")
    private LocalDateTime createTime;

    @Schema(description = "更新时间")
    private LocalDateTime updateTime;
}
