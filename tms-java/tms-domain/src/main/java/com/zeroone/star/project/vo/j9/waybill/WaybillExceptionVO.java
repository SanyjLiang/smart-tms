package com.zeroone.star.project.vo.j9.waybill;

import com.fasterxml.jackson.annotation.JsonFormat;
import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

import java.time.LocalDateTime;

/**
 * @author L
 * 运单异常显示对象
 * 对应数据库表->t_waybill_exception
 */
@Data
@Schema(description = "运单异常显示对象")
public class WaybillExceptionVO {
    @Schema(description = "异常ID", example = "1")
    private Long exceptionId;

    @Schema(description = "运单ID", example = "15")
    private Long waybillId;

    @Schema(description = "异常类型 10装货地点位置异常 20卸货地点位置异常", example = "10")
    private Integer exceptionType;

    @Schema(description = "异常类型名称", example = "装货地点位置异常")
    private String exceptionTypeName;

    @Schema(description = "异常描述", example = "车辆到达位置与计划装货地点不一致")
    private String exceptionMessage;

    @Schema(description = "触发人名称", example = "张三")
    private String createUserName;

    @Schema(description = "触发时间", example = "2026-11-16 22:03:02")
    @JsonFormat(pattern = "yyyy-MM-dd HH:mm:ss")
    private LocalDateTime createTime;
}




