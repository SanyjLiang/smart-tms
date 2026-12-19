package com.zeroone.star.project.dto.j9.waybill;

import com.fasterxml.jackson.annotation.JsonIgnore;
import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.AssertTrue;
import jakarta.validation.constraints.NotNull;
import jakarta.validation.constraints.Positive;
import jakarta.validation.constraints.Size;
import lombok.Data;

/**
 * 新增运单异常请求对象。
 * 对应数据库表 -> t_waybill_exception
 * @author L
 */
@Data
@Schema(description = "新增运单异常请求对象")
public class WaybillExceptionAddDTO {
    @NotNull(message = "运单ID不能为空")
    @Positive(message = "运单ID必须大于0")
    @Schema(description = "运单ID", example = "15", requiredMode = Schema.RequiredMode.REQUIRED)
    private Long waybillId;

    @NotNull(message = "异常类型不能为空")
    @Schema(description = "异常类型 10装货地点位置异常 20卸货地点位置异常", example = "10",
            allowableValues = {"10", "20"}, requiredMode = Schema.RequiredMode.REQUIRED)
    private Integer exceptionType;

    @Size(max = 1000, message = "异常描述不能超过1000个字符")
    @Schema(description = "异常描述，允许为空，最长1000个字符", example = "车辆到达位置与计划装货地点不一致")
    private String exceptionMessage;
    @JsonIgnore
    @Schema(hidden = true)
    @AssertTrue(message = "异常类型只能为10或20")
    public boolean isExceptionTypeValid() {
        return exceptionType == null || exceptionType == 10 || exceptionType == 20;
    }
}