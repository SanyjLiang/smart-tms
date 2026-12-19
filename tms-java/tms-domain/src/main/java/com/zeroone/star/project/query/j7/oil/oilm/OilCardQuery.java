package com.zeroone.star.project.query.j7.oil.oilm;

import com.zeroone.star.project.query.PageQuery;
import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;
import org.springframework.format.annotation.DateTimeFormat;

import java.time.LocalDateTime;


/**
 * <p>
 * 描述：油卡查询对象
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author jiuwei
 * @version 1.0.0
 */
@Data
@Schema(description = "油卡查询对象")
public class OilCardQuery extends PageQuery {
    @Schema(description = "油卡类型：1主卡 2副卡",example = "1")
    private Integer type;

    @Schema(description = "关键字", example = "油卡卡号/持卡司机/持卡车/创建人")
    private String keyword;

    @Schema(description = "燃料类型", example = "汽油/柴油")
    private Integer fuelType;

    @Schema(description = "创建开始时间", example = "2026-01-01 00:00:00")
    @DateTimeFormat(pattern = "yyyy-MM-dd HH:mm:ss")
    private LocalDateTime createTimeBegin;

    @Schema(description = "创建结束时间", example = "2026-12-31 23:59:59")
    @DateTimeFormat(pattern = "yyyy-MM-dd HH:mm:ss")
    private LocalDateTime createTimeEnd;

    @Schema(description = "充值开始时间", example = "2026-01-01 00:00:00")
    @DateTimeFormat(pattern = "yyyy-MM-dd HH:mm:ss")
    private LocalDateTime rechargeTimeBegin;

    @Schema(description = "充值结束时间", example = "2026-12-31 23:59:59")
    @DateTimeFormat(pattern = "yyyy-MM-dd HH:mm:ss")
    private LocalDateTime rechargeTimeEnd;

    @Schema(description = "是否禁用", example = " true=禁用/false=启用")
    private Boolean disabledFlag;

    @Schema(description = "主卡ID（副卡 Tab 按主卡筛选）", example = "278319282931")
    private Long masterOilCardId;

    @Schema(description = "所属公司ID", example = "1")
    private Long enterpriseId;
}
