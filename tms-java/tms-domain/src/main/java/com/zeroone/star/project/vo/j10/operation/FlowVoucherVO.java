package com.zeroone.star.project.vo.j10.operation;

import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

@Data
@Schema(description = "资金流水凭证文件")
public class FlowVoucherVO {

    @Schema(description = "文件存储标识，用于查询预览或下载地址", example = "pr/pay-order/receipt.png")
    private String fileKey;

    @Schema(description = "前端展示的文件名。找不到文件信息时可为空", example = "付款回单.png")
    private String fileName;
}
