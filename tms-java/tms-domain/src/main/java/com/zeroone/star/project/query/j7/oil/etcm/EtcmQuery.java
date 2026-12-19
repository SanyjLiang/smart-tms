package com.zeroone.star.project.query.j7.oil.etcm;

import com.fasterxml.jackson.annotation.JsonFormat;
import com.zeroone.star.project.query.PageQuery;
import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Getter;
import lombok.Setter;
import lombok.ToString;
import org.springframework.format.annotation.DateTimeFormat;

import java.util.Date;
@Getter
@Setter
@ToString
public class EtcmQuery extends PageQuery {
    @Schema(description = "EtcID", example = "1")
    private Long etcId;
    @Schema(description = "关键词（ETC卡号/创建人）", example = "admin")
    private String keyWords;
    @Schema(description = "创建时间开始时间", example = "2023-07-07 07:07:07")
    @JsonFormat(pattern = "yyyy-MM-dd HH:mm:ss", timezone = "GMT+8")
    @DateTimeFormat(pattern = "yyyy-MM-dd HH:mm:ss")
    private Date createTimeStart;
    @Schema(description = "创建时间结束时间", example = "2023-07-07 07:07:07")
    @JsonFormat(pattern = "yyyy-MM-dd HH:mm:ss", timezone = "GMT+8")
    @DateTimeFormat(pattern = "yyyy-MM-dd HH:mm:ss")
    private Date createTimeEnd;
    @Schema(description = "禁用状态(0 启用 1禁用)", example = "0", requiredMode = Schema.RequiredMode.REQUIRED)
    private Boolean disabledFlag;
}
