package com.zeroone.star.project.vo.j9.waybill;

import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

/** 运单页面使用的附件信息。 */
@Data
@Schema(description = "运单附件")
public class WaybillAttachmentVO {
    @Schema(description = "附件名称")
    private String fileName;
    @Schema(description = "附件访问地址")
    private String fileUrl;
}
