package com.zeroone.star.project.dto.j5.shipper;

import com.fasterxml.jackson.annotation.JsonFormat;
import com.zeroone.star.project.vo.j5.shipper.InvoiceVO;
import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;
import lombok.EqualsAndHashCode;

import java.time.LocalDateTime;

/**
 * @author 严家星
 * @version 1.0.0
 * @date 2026/11/21
 */
@Data
@EqualsAndHashCode(callSuper = true)
@Schema(description = "发票信息")
public class InvoiceDTO extends InvoiceVO {

    @Schema(description = "往来机构id", example = "1001", requiredMode = Schema.RequiredMode.REQUIRED)
    private Long shipperId;

    @Schema(description = "创建时间", example = "2026-11-21 10:00:00")
    @JsonFormat(pattern = "yyyy-MM-dd HH:mm:ss", timezone = "GMT+8")
    private LocalDateTime createTime;

    @Schema(description = "更新时间", example = "2026-11-21 10:30:00")
    @JsonFormat(pattern = "yyyy-MM-dd HH:mm:ss", timezone = "GMT+8")
    private LocalDateTime updateTime;
}