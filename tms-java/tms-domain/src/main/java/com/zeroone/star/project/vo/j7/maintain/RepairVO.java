package com.zeroone.star.project.vo.j7.maintain;

import com.fasterxml.jackson.databind.annotation.JsonSerialize;
import com.fasterxml.jackson.databind.ser.std.ToStringSerializer;
import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

import java.io.Serializable;
import java.time.LocalDate;
import java.time.LocalDateTime;
import java.util.List;

/**
 * <p>
 * 描述：维修数据展示对象
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author 啵挨白
 * @version 1.0.0
 */
@Data
@Schema(description = "维修数据对象")
public class RepairVO implements Serializable {

    private static final long serialVersionUID = 1L;

    @Schema(description = "维修ID", example = "1")
    @JsonSerialize(using = ToStringSerializer.class)
    private Long repairId;

    @Schema(description = "维修类型 1车辆 2挂车", example = "1")
    private Integer moduleType;

    @Schema(description = "维修对象ID", example = "1")
    @JsonSerialize(using = ToStringSerializer.class)
    private Long moduleId;

    @Schema(description = "维修对象名称（车牌号或托架号）", example = "豫CN478S")
    private String moduleName;

    @Schema(description = "维修厂家ID", example = "1")
    @JsonSerialize(using = ToStringSerializer.class)
    private Long repairPlantId;

    @Schema(description = "维修厂家名称", example = "华夏路汽修厂")
    private String repairPlantName;

    @Schema(description = "维修人", example = "张德友")
    private String repairPerson;

    @Schema(description = "维修时间", example = "2026-03-28")
    private LocalDate repairDate;

    @Schema(description = "维修内容列表")
    private List<RepairContentVO> contents;

    @Schema(description = "维修配件附件（图片URL）", example = "http://192.168.220.128:8888/group1/M00/00/00/xxx.png")
    private String attachment;

    @Schema(description = "备注", example = "备注信息")
    private String remark;

    @Schema(description = "创建人", example = "1024lab")
    private String createUserName;

    @Schema(description = "创建时间", example = "2026-03-28 01:52:34")
    private LocalDateTime createTime;
}
