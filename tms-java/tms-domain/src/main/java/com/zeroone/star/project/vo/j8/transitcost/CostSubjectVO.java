package com.zeroone.star.project.vo.j8.transitcost;

import com.fasterxml.jackson.annotation.JsonFormat;
import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;
import org.springframework.format.annotation.DateTimeFormat;

import java.time.LocalDateTime;

/**
 * <p>
 * 描述：在途费用-费用科目 列表项
 * </p>
 * <p>对应表 t_car_cost_category</p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author 长梦
 * @version 1.0.0
 */
@Data
@Schema(description = "在途费用科目VO")
public class CostSubjectVO {

    @Schema(description = "费用科目ID", example = "13", requiredMode = Schema.RequiredMode.REQUIRED)
    private Long categoryId;

    @Schema(description = "费用科目名称", example = "修车费", requiredMode = Schema.RequiredMode.REQUIRED)
    private String categoryName;

    @Schema(description = "费用类型(10-现金，20-油费，30-ETC，40-尿素)", example = "10", requiredMode = Schema.RequiredMode.REQUIRED)
    private Integer costType;

    @Schema(description = "支付方式(1-现金，2-油卡，3-ETC卡)", example = "1", requiredMode = Schema.RequiredMode.REQUIRED)
    private Integer payMode;

    @Schema(description = "排序，数字越小越靠前", example = "0", requiredMode = Schema.RequiredMode.REQUIRED)
    private Integer sort;

    @Schema(description = "创建时间", example = "2026-11-18 10:00:00", requiredMode = Schema.RequiredMode.REQUIRED)
    @JsonFormat(pattern = "yyyy-MM-dd HH:mm:ss", timezone = "GMT+8")
    @DateTimeFormat(pattern = "yyyy-MM-dd HH:mm:ss")
    private LocalDateTime createTime;

    @Schema(description = "更新时间", example = "2026-11-18 10:00:00", requiredMode = Schema.RequiredMode.REQUIRED)
    @JsonFormat(pattern = "yyyy-MM-dd HH:mm:ss", timezone = "GMT+8")
    @DateTimeFormat(pattern = "yyyy-MM-dd HH:mm:ss")
    private LocalDateTime updateTime;
}
