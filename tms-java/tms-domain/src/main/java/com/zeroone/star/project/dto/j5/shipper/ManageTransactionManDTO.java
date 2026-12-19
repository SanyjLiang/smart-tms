package com.zeroone.star.project.dto.j5.shipper;

import com.fasterxml.jackson.annotation.JsonFormat;
import io.swagger.v3.oas.annotations.media.Schema;
import org.springframework.format.annotation.DateTimeFormat;

import java.math.BigDecimal;
import java.util.Date;

@Schema(description = "管理业务负责人传递的参数")
public class ManageTransactionManDTO {
    @Schema(description = "货主名称", example = "才寻鲲", requiredMode = Schema.RequiredMode.REQUIRED)
    private String consignor;
    @Schema(description = "货主简称")
    private String shortName;
    @Schema(description = "货主类型，0企业 1个人", requiredMode = Schema.RequiredMode.REQUIRED)
    private int shipperNature;
    @Schema(description = "是否开发票")
    private int make_invoice_flag;
    @Schema(description = "税点")
    private BigDecimal taxPoint;
    @Schema(description = "所在地区")
    private String area;
    @Schema(description = "等级")
    private int grade;
    @Schema(description = "客服负责人id")
    private long customerServiceId;
    @Schema(description = "账期")
    private int accountPeriod;
    @Schema(description = "备注")
    private String remark;
    @JsonFormat(pattern = "yyyy-MM-dd HH-mm-ss", timezone = "GMT+8")
    @DateTimeFormat(pattern = "yyyy-MM-dd HH-mm-ss")
    @Schema(description = "创建时间")
    private Date createTime;
    @Schema(description = "最近跟进时间")
    @JsonFormat(pattern = "yyyy-MM-dd HH-mm-ss", timezone = "GMT+8")
    @DateTimeFormat(pattern = "yyyy-MM-dd HH-mm-ss")
    private Date trackTime;
    @Schema(description = "最近跟进记录")
    private String trackContent;
    @Schema(description = "业务负责人id")
    private long managerId;
    @Schema(description = "审核状态")
    private int auditStatus;
    @Schema(description = "创建人")
    private long createUserId;
    @Schema(description = "校验状态")
    private long verifyFlag;
    @Schema(description = "标签")
    private int tagType;
}