package com.zeroone.star.project.vo.j2.sm.ar;

import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

/**
 * 地区名称节点返回对象。
 *
 * <p>
 * 用于左侧地区树、下拉框和级联选择器。
 * childCount 和 hasChildren 为查询时计算字段，不对应数据库字段。
 * </p>
 *
 * @author aliaosha
 * @version 1.0.0
 */
@Data
@Schema(description = "地区名称节点返回对象")
public class AreaNodeVO {

        /**
         * 地区编码。
         */
        @Schema(description = "地区编码", example = "110000")
        private Long areaCode;

        /**
         * 父级地区编码，0 表示顶级地区。
         */
        @Schema(description = "父级地区编码，0表示顶级地区", example = "0")
        private Long parentCode;

        /**
         * 地区名称。
         */
        @Schema(description = "地区名称", example = "北京市")
        private String areaName;

        /**
         * 地区全称。
         */
        @Schema(description = "地区全称", example = "北京市")
        private String fullName;

        /**
         * 地区层级：1省、2市、3县区、4街道乡镇。
         */
        @Schema(description = "地区层级：1省、2市、3县区、4街道乡镇", example = "1")
        private Integer depth;

        /**
         * 下级地区数量。
         */
        @Schema(description = "下级地区数量", example = "1")
        private Long childCount;

        /**
         * 是否存在下级地区。
         */
        @Schema(description = "是否存在下级地区", example = "true")
        private Boolean hasChildren;
}