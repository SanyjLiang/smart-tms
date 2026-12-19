package com.zeroone.star.project.query.j1.employee;

import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

import java.io.Serializable;

/**
 * <p>
 * 描述：排序项
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author gffish
 * @version 1.0.0
 */
@Data
@Schema(description = "排序项")
public class SortItem implements Serializable {

    @Schema(description = "是否升序：true正序、false倒序", example = "true")
    private Boolean isAsc;

    @Schema(description = "排序字段", example = "create_time")
    private String column;
}
