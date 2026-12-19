package com.zeroone.star.project.vo.j4.bizoffice.pic;

import com.fasterxml.jackson.annotation.JsonFormat;
import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

import java.time.LocalDateTime;

/**
 * <p>
 * 描述：APP轮播显示数据对象
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author 年年年年
 * @version 1.0.0
 */
@Schema(description = "APP轮播")
@Data
public class PicVO {
    @Schema(description = "主键id", example = "1", requiredMode = Schema.RequiredMode.REQUIRED)
    private Long picId;

    @Schema(description = "投放类型", example = "1", requiredMode = Schema.RequiredMode.REQUIRED)
    private Integer type;

    @Schema(description = "图片标题", example = "图片标题", requiredMode = Schema.RequiredMode.REQUIRED)
    private String title;

    @Schema(description = "备注", example = "备注信息")
    private String remark;

    @Schema(description = "图片链接key", example = "img/2026/pic.png", requiredMode = Schema.RequiredMode.REQUIRED)
    private String imgKey;

    @Schema(description = "是否启用：true 启用，false 禁用", example = "true",
            requiredMode = Schema.RequiredMode.REQUIRED)
    private Boolean enableFlag;

    @Schema(description = "排序", example = "0", requiredMode = Schema.RequiredMode.REQUIRED)
    private Integer seq;

    @Schema(description = "开始有效时间", example = "2026-01-01 00:00:00", requiredMode = Schema.RequiredMode.REQUIRED)
    @JsonFormat(pattern = "yyyy-MM-dd HH:mm:ss")
    private LocalDateTime startTime;

    @Schema(description = "结束有效时间", example = "2026-12-31 23:59:59", requiredMode = Schema.RequiredMode.REQUIRED)
    @JsonFormat(pattern = "yyyy-MM-dd HH:mm:ss")
    private LocalDateTime endTime;

    @Schema(description = "添加时间", example = "2026-11-19 10:00:00")
    @JsonFormat(pattern = "yyyy-MM-dd HH:mm:ss")
    private LocalDateTime createTime;

    @Schema(description = "创建人名称", example = "admin")
    private String createUserName;
}
