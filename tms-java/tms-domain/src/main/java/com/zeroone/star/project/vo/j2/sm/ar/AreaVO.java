package com.zeroone.star.project.vo.j2.sm.ar;

import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

/**
 * 地区列表返回对象。
 *
 * <p>
 * 对应右侧子级地区列表，childCount 为查询时统计的下级地区数量。
 * </p>
 *
 * @author aliaosha
 * @version 1.0.0
 */
@Data
@Schema(description = "地区列表返回对象")
public class AreaVO {

    /**
     * 地区编码。
     */
    @Schema(description = "地区编码", example = "110101")
    private Long areaCode;

    /**
     * 父级地区编码。
     */
    @Schema(description = "父级地区编码", example = "110100")
    private Long parentCode;

    /**
     * 地区名称。
     */
    @Schema(description = "地区名称", example = "东城区")
    private String areaName;

    /**
     * 地区全称。
     */
    @Schema(description = "地区全称", example = "北京市东城区")
    private String fullName;

    /**
     * 地区层级：1省、2市、3县区、4街道乡镇。
     */
    @Schema(description = "地区层级：1省、2市、3县区、4街道乡镇", example = "3")
    private Integer depth;

    /**
     * 下级地区数量。
           */
    @Schema(description = "下级地区数量", example = "0")
    private Long childCount;
}