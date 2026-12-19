package com.zeroone.star.project.vo.j5.shipper.sgzj;

import com.fasterxml.jackson.annotation.JsonFormat;
import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

import java.time.LocalDateTime;

/**
 * 分页列表VO + 详情VO（复用）
 */
@Data
@Schema(description = "货主跟进记录返回VO")
public class TraceReviewVO {
    @Schema(description = "主键ID", example = "1")
    private Long trackId;

    @Schema(description = "员工id", example = "10001")
    private Long employeeId;

    @Schema(description = "货主ID", example = "20001")
    private Long shipperId;

    @Schema(description = "跟进方式", example = "1")
    private Integer trackWay;

    @Schema(description = "被拜访人名称", example = "张三")
    private String intervieweeName;

    @Schema(description = "跟进时间", example = "2026-11-21 10:30:00")
    @JsonFormat(pattern = "yyyy-MM-dd HH:mm:ss", timezone = "GMT+8")
    private LocalDateTime trackTime;

    @Schema(description = "跟进内容", example = "沟通下次发货计划")
    private String trackContent;

    @Schema(description = "下次跟进时间", example = "2026-11-28 10:00:00")
    @JsonFormat(pattern = "yyyy-MM-dd HH:mm:ss", timezone = "GMT+8")
    private LocalDateTime nextTrackTime;

    @Schema(description = "备注", example = "客户意向较好")
    private String remark;

    @Schema(description = "附件地址", example = "/upload/xxx.pdf")
    private String attachment;

    @Schema(description = "操作IP", example = "127.0.0.1")
    private String ip;

    @Schema(description = "创建时间", example = "2026-11-21 10:30:00")
    @JsonFormat(pattern = "yyyy-MM-dd HH:mm:ss", timezone = "GMT+8")
    private LocalDateTime createTime;
}
