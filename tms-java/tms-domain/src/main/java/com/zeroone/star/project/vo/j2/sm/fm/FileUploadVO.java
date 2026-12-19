package com.zeroone.star.project.vo.j2.sm.fm;

import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

/**
 * 上传成功后给前端的的信息
 */
@Schema(description = "文件上传结果显示对象")
@Data
public class FileUploadVO {
    @Schema(description = "文件编号", example = "1")
    private Long fileId;

    @Schema(description = "文件名", example = "company.png")
    private String fileName;

    @Schema(description = "文件存储标识", example = "pu/common/8f3a1c.png")
    private String fileKey;

    @Schema(description = "文件访问地址", example = "http://192.168.100.131:8888/group1/M00/00/00/8f3a1c.png")
    private String fileUrl;

    @Schema(description = "文件类型", example = "JPG")
    private String fileType;

    @Schema(description = "文件大小（单位：字节）", example = "102400")
    private Integer fileSize;
}
