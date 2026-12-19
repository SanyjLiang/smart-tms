package com.zeroone.star.project.dto.j8.receivable;

import com.fasterxml.jackson.annotation.JsonFormat;
import com.zeroone.star.project.dto.FileDTO;
import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.NotEmpty;
import jakarta.validation.constraints.NotNull;
import lombok.Data;

import java.time.LocalDateTime;
import java.util.List;

/**
 * <p>
 * 描述：提交核算入参
 * </p>
 * <p>对应表 t_waybill（运单），一次提交一批，按货主 + 账期归集进 t_receive_order（收款单）</p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author wumeng
 * @version 1.0.0
 */
@Data
@Schema(description = "提交核算入参")
public class SubmitSettlementDTO {

    @Schema(description = "运单ID列表，必须传数组；只提交一张也要写成 [1]", example = "[1,2]")
    @NotEmpty(message = "运单ID不能为空")
    @JsonFormat(with = JsonFormat.Feature.ACCEPT_SINGLE_VALUE_AS_ARRAY)
    private List<Long> waybillIds;

    @Schema(description = "业务日期，提交后回写运单 business_date，并以此归集账期",
            type = "string", format = "date-time", example = "2026-11-18 09:30:00")
    @NotNull(message = "业务日期不能为空")
    private LocalDateTime businessDate;

    @Schema(description = "备注，写入收款单 remark")
    private String remark;

    @Schema(description = "附件数组，落库取第一个文件的 url 写入收款单 attachment",
            example = "[{\"url\":\"group1/M00/00/00/demo.jpg\",\"name\":\"对账单.jpg\",\"size\":102400}]")
    private List<FileDTO> attachment;
}
