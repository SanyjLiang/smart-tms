package com.zeroone.star.project.vo.j7.maintain;

import com.fasterxml.jackson.annotation.JsonFormat;
import io.swagger.v3.oas.annotations.media.Schema;
import lombok.AllArgsConstructor;
import lombok.Data;
import lombok.NoArgsConstructor;
import org.springframework.format.annotation.DateTimeFormat;

import java.time.LocalDateTime;
import java.util.Date;

/**
 * 维修地点VO
 *
 */
@Data
@AllArgsConstructor
@NoArgsConstructor
@Schema(description = "维修地点VO")
public class repairPlantVO {
    @Schema(description = "维修工厂ID", example = "1", requiredMode = Schema.RequiredMode.REQUIRED)
    private Long repairPlantId;
    @Schema(description = "维修工厂名称", example = "XX维修工厂", requiredMode = Schema.RequiredMode.REQUIRED)
    private String repairPlantName;
    @Schema(description = "企业ID", example = "1", requiredMode = Schema.RequiredMode.REQUIRED)
    private Long enterpriseId;
    @Schema(description = "联系人姓名", example = "张三", requiredMode = Schema.RequiredMode.REQUIRED)
    private String contactName;
    @Schema(description = "联系电话", example = "13800138000", requiredMode = Schema.RequiredMode.REQUIRED)
    private String contactPhone;
    @Schema(description = "省份编码", example = "350000", requiredMode = Schema.RequiredMode.REQUIRED)
    private String provinceCode;
    @Schema(description = "城市编码", example = "350200", requiredMode = Schema.RequiredMode.REQUIRED)
    private String cityCode;
    @Schema(description = "区县编码", example = "350211", requiredMode = Schema.RequiredMode.REQUIRED)
    private String areaCode;
    @Schema(description = "地址区域", example = "集美区", requiredMode = Schema.RequiredMode.REQUIRED)
    private String addressArea;
    @Schema(description = "详细地址", example = "XX街道XX号", requiredMode = Schema.RequiredMode.REQUIRED)
    private String addressDetail;
    @Schema(description = "备注", example = "备注信息", requiredMode = Schema.RequiredMode.REQUIRED)
    private String remark;
    @Schema(description = "禁用状态(0 启用 1禁用)", example = "0", requiredMode = Schema.RequiredMode.REQUIRED)
    private Integer disabledFlag;
    @Schema(description = "删除状态(0 未删除 1已删除)", example = "0", requiredMode = Schema.RequiredMode.REQUIRED)
    private Integer deletedFlag;
    @Schema(description = "创建人", example = "admin", requiredMode = Schema.RequiredMode.REQUIRED)
    private String createUserName;
    @Schema(description = "更新人", example = "admin", requiredMode = Schema.RequiredMode.REQUIRED)
    private String updateUserName;
    @Schema(description = "更新时间", example = "2023-07-07 07:07:07", requiredMode = Schema.RequiredMode.REQUIRED)
    @JsonFormat(pattern = "yyyy-MM-dd HH:mm:ss", timezone = "GMT+8")
    @DateTimeFormat(pattern = "yyyy-MM-dd HH:mm:ss")
    private LocalDateTime updateTime;
    @Schema(description = "创建时间", example = "2023-07-07 07:07:07", requiredMode = Schema.RequiredMode.REQUIRED)
    private LocalDateTime createTime;
}
