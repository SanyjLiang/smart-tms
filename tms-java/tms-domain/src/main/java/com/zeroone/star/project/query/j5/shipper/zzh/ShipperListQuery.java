package com.zeroone.star.project.query.j5.shipper.zzh;

import com.zeroone.star.project.query.PageQuery;
import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;
import lombok.EqualsAndHashCode;

import java.io.Serial;
import java.io.Serializable;
import java.math.BigDecimal;

/**
 * 获取货主列表入参
 * @author j5-zzh
 * @version 1.0.0
 */
@Data
@EqualsAndHashCode(callSuper = true)
@Schema(description = "获取货主列表入参")
public class ShipperListQuery extends PageQuery implements Serializable {
    @Serial
    private static final long serialVersionUID = 1L;

    @Schema(description = "关键字，模糊匹配货主名称/货主简称/创建人", example = "易迅")
    private String keyword;

    @Schema(description = "货主简称（表头筛选，模糊）", example = "易迅科技")
    private String shortName;

    @Schema(description = "货主名称（表头筛选，模糊）", example = "易迅科技有限")
    private String consignor;

    @Schema(description = "所在地区（下拉）", example = "华东")
    private String area;

    @Schema(description = "货主类型：0企业 1个人（下拉）", example = "0")
    private Integer shipperNature;

    @Schema(description = "校验状态（下拉），如：已校验", example = "1")
    private Integer verifyFlag;

    @Schema(description = "标签（下拉）")
    private Integer tagType;

    @Schema(description = "等级（下拉）")
    private Integer grade;

    @Schema(description = "业务关系（下拉）")
    private Integer shipperType;

    @Schema(description = "税点（表头筛选）", example = "9")
    private BigDecimal taxPoint;

    @Schema(description = "业务负责人id（下拉）")
    private Long managerId;

    @Schema(description = "客服负责人id（下拉）")
    private Long customerServiceId;

    @Schema(description = "审核状态（下拉）：1待审核 2审核通过 3审核驳回", example = "2")
    private Integer auditStatus;

    @Schema(description = "创建人（表头筛选，模糊）", example = "1024qkj")
    private String createUserName;

    @Schema(description = "是否只看「无业务负责人」标签页（原型 Tab：全部 / 无业务负责人）", example = "false")
    private Boolean onlyNoManager;
}
