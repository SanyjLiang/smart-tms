package com.zeroone.star.project.dto.j5.shipper.clrdja;

import com.fasterxml.jackson.annotation.JsonFormat;
import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.NotBlank;
import jakarta.validation.constraints.NotNull;
import lombok.Data;

import java.time.LocalDateTime;

@Data
@Schema(description = "新增跟进记录DTO")
public class FollowAddDTO {

    @Schema(description = "跟进方式", example = "1", requiredMode = Schema.RequiredMode.REQUIRED)
    @NotNull(message = "跟进方式不能为空")
    private Integer trackWay;

    @Schema(description = "被拜访人名称", example = "张三", requiredMode = Schema.RequiredMode.REQUIRED)
    @NotBlank(message = "被拜访人名称不能为空")
    private String intervieweeName;

    @Schema(description = "跟进时间", example = "2026-11-21 10:30:00", requiredMode = Schema.RequiredMode.REQUIRED)
    @NotNull(message = "跟进时间不能为空")
    @JsonFormat(pattern = "yyyy-MM-dd HH:mm:ss", timezone = "GMT+8")
    private LocalDateTime trackTime;

    @Schema(description = "跟进内容", example = "沟通下次发货计划", requiredMode = Schema.RequiredMode.NOT_REQUIRED)
    private String trackContent;

    @Schema(description = "下次跟进时间", example = "2026-11-28 10:00:00", requiredMode = Schema.RequiredMode.NOT_REQUIRED)
    @JsonFormat(pattern = "yyyy-MM-dd HH:mm:ss", timezone = "GMT+8")
    private LocalDateTime nextTrackTime;

    @Schema(description = "备注", example = "客户意向较好", requiredMode = Schema.RequiredMode.NOT_REQUIRED)
    private String remark;
}
