package com.zeroone.star.project.vo.j9.waybill;

import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

/**
 * 上传回单响应。
 */
@Data
@Schema(description = "上传回单结果")
public class UploadReceiptVO {

    @Schema(description = "运单ID", example = "1", requiredMode = Schema.RequiredMode.REQUIRED)
    private Long waybillId;

    @Schema(description = "回单附件地址，对应t_waybill.receipt_attachment",
            example = "https://example.com/receipts/receipt.jpg",
            requiredMode = Schema.RequiredMode.REQUIRED)
    private String receiptAttachment;
}
