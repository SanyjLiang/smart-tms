package com.zeroone.star.project.dto.j5.shipper;

import com.fasterxml.jackson.annotation.JsonFormat;
import io.swagger.v3.oas.annotations.media.Schema;
import org.springframework.format.annotation.DateTimeFormat;

import java.util.Date;

@Schema(description = "检验状态")
public class StatuDTO {
    @Schema(description = "货主名称",example = "才寻鲲",requiredMode = Schema.RequiredMode.REQUIRED)
    private String consignor;
    @Schema(description = "货主简称")
    private String shortName;
    @Schema(description = "货主类型，0企业 1个人",requiredMode = Schema.RequiredMode.REQUIRED)
    private int shipperNature;
    @Schema(description = "校验状态")
    private long verifyFlag;
    @Schema(description = "标签")
    private int tagType;
    @JsonFormat(pattern = "yyyy-MM-dd HH-mm-ss",timezone = "GMT+8")
    @DateTimeFormat(pattern = "yyyy-MM-dd HH-mm-ss")
    @Schema(description = "创建时间")
    private Date createTime;
}
