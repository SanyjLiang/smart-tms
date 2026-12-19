package com.zeroone.star.project.dto.j7.maintain;

import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.Valid;
import jakarta.validation.constraints.Max;
import jakarta.validation.constraints.Min;
import jakarta.validation.constraints.NotBlank;
import jakarta.validation.constraints.NotEmpty;
import jakarta.validation.constraints.NotNull;
import jakarta.validation.constraints.Size;
import lombok.Data;

import java.io.Serializable;
import java.time.LocalDate;
import java.util.List;

/**
 * <p>
 * 描述：新增维修入参
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author 啵挨白
 * @version 1.0.0
 */
@Data
@Schema(description = "新增维修入参")
public class RepairAddDTO implements Serializable {

    private static final long serialVersionUID = 1L;

    @Schema(description = "维修类型：1车辆 2挂车", example = "1",
            allowableValues = {"1", "2"}, requiredMode = Schema.RequiredMode.REQUIRED)
    @NotNull(message = "维修类型不能为空")
    @Min(value = 1, message = "维修类型只能是1车辆、2挂车")
    @Max(value = 2, message = "维修类型只能是1车辆、2挂车")
    private Integer moduleType;

    @Schema(description = "维修对象ID（车辆ID或挂车ID）", example = "1",
            requiredMode = Schema.RequiredMode.REQUIRED)
    @NotNull(message = "维修对象不能为空")
    private Long moduleId;

    @Schema(description = "维修厂家ID", example = "1", requiredMode = Schema.RequiredMode.REQUIRED)
    @NotNull(message = "维修厂家不能为空")
    private Long repairPlantId;

    @Schema(description = "维修人", example = "张德友", requiredMode = Schema.RequiredMode.REQUIRED)
    @NotBlank(message = "维修人不能为空")
    @Size(max = 100, message = "维修人长度不能超过100")
    private String repairPerson;

    @Schema(description = "维修时间", example = "2026-03-28", requiredMode = Schema.RequiredMode.REQUIRED)
    @NotNull(message = "维修时间不能为空")
    private LocalDate repairDate;

    @Schema(description = "维修内容列表", requiredMode = Schema.RequiredMode.REQUIRED)
    @NotEmpty(message = "维修内容不能为空")
    @Valid
    private List<RepairContentDTO> contents;

    @Schema(description = "维修配件附件（图片URL）",
            example = "http://192.168.220.128:8888/group1/M00/00/00/xxx.png")
    @Size(max = 1000, message = "维修配件附件地址长度不能超过1000")
    private String attachment;

    @Schema(description = "备注", example = "备注信息")
    @Size(max = 500, message = "备注长度不能超过500")
    private String remark;
}
