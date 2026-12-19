package com.zeroone.star.project.query.j2.sm.fm;

import com.zeroone.star.project.query.PageQuery;
import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Getter;
import lombok.Setter;
import lombok.ToString;

/**
 * 获取文件列表时的筛选条件
 */
@Getter
@Setter
@ToString
public class FileQuery extends PageQuery {
    /**
     * 关键词查询
     */
    @Schema(description = "查询文件名", example = "company")
    private String fileName;
    @Schema(description = "查询文件分类", example = "3")
    private Integer folderType;
    @Schema(description = "查询文件类型", example = "JPG")
    private String fileType;
}
