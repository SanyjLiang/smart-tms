package com.zeroone.star.project.vo.j7.maintain;

import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

import java.io.Serializable;
import java.math.BigDecimal;
import java.time.LocalDateTime;

/**
 * <p>
 * 描述：审车数据展示对象
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author j7组
 * @version 1.0.0
 */
@Data
@Schema(description = "审车数据对象")
public class ReviewVO implements Serializable {

    private static final long serialVersionUID = 1L;

    @Schema(description = "审车表ID", example = "1")
    private Long reviewId;

    @Schema(description = "车辆ID", example = "1")
    private Long vehicleId;

    @Schema(description = "车牌号", example = "苏A12345")
    private String vehicleNumber;

    @Schema(description = "企业ID", example = "1")
    private Long enterpriseId;

    @Schema(description = "审车人", example = "张三")
    private String reviewPerson;

    @Schema(description = "审车费用", example = "300.00")
    private BigDecimal reviewAmount;

    @Schema(description = "审车地点", example = "XX车管所")
    private String reviewPlant;

    @Schema(description = "备注", example = "备注信息")
    private String remark;

    @Schema(description = "审车时间", example = "2026-11-19 10:00:00")
    private LocalDateTime reviewDate;

    @Schema(description = "创建人ID", example = "1")
    private Long createUserId;

    @Schema(description = "创建人", example = "张三")
    private String createUserName;

    @Schema(description = "更新人ID", example = "1")
    private Long updateUserId;

    @Schema(description = "更新人", example = "张三")
    private String updateUserName;

    @Schema(description = "创建时间", example = "2026-11-19 10:00:00")
    private LocalDateTime createTime;

    @Schema(description = "更新时间", example = "2026-11-19 10:00:00")
    private LocalDateTime updateTime;
}
