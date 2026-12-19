package com.zeroone.star.project.dto.j9.waybill;

import com.fasterxml.jackson.databind.annotation.JsonDeserialize;
import com.zeroone.star.project.support.j9.waybill.StrictLongDeserializer;
import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.NotBlank;
import jakarta.validation.constraints.NotNull;
import jakarta.validation.constraints.Positive;
import jakarta.validation.constraints.Size;
import lombok.Data;

/**
 * 上传回单请求，对应运单表的回单附件字段。
 */
@Data
@Schema(description = "上传回单请求")
public class UploadReceiptDTO {

    @Schema(description = "运单ID，对应t_waybill.waybill_id", example = "1", defaultValue = "1",
            requiredMode = Schema.RequiredMode.REQUIRED)
    @NotNull(message = "运单ID不能为空")
    @Positive(message = "运单ID必须大于0")
    @JsonDeserialize(using = StrictLongDeserializer.class)
    private Long waybillId;

    @Schema(description = "公共文件上传接口返回的回单附件地址，对应receipt_attachment",
            example = "https://example.com/receipts/receipt.jpg",
            defaultValue = "https://example.com/receipts/receipt.jpg",
            maxLength = 1000, requiredMode = Schema.RequiredMode.REQUIRED)
    @NotBlank(message = "回单附件不能为空")
    @Size(max = 1000, message = "回单附件地址不能超过1000个字符")
    private String receiptAttachment;
}
