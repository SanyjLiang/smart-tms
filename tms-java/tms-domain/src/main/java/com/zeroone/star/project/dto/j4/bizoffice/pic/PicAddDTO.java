package com.zeroone.star.project.dto.j4.bizoffice.pic;

import com.fasterxml.jackson.annotation.JsonFormat;
import com.fasterxml.jackson.annotation.JsonIgnore;
import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.AssertTrue;
import jakarta.validation.constraints.Min;
import jakarta.validation.constraints.NotBlank;
import jakarta.validation.constraints.NotNull;
import jakarta.validation.constraints.Size;
import lombok.Data;

import java.time.LocalDateTime;

/**
 * <p>
 * 描述：APP轮播新增传输数据对象
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author 年年年年
 * @version 1.0.0
 */
@Schema(description = "APP轮播新增DTO")
@Data
public class PicAddDTO {
    @NotNull(message = "投放类型不能为空")
    @Schema(description = "投放类型", example = "1", requiredMode = Schema.RequiredMode.REQUIRED)
    private Integer type;

    @NotBlank(message = "图片标题不能为空")
    @Size(min = 1, max = 50, message = "图片标题长度需为1-50个字符")
    @Schema(description = "图片标题", example = "图片标题", requiredMode = Schema.RequiredMode.REQUIRED)
    private String title;

    @Size(max = 500, message = "备注长度不能超过500")
    @Schema(description = "备注", example = "备注信息")
    private String remark;

    @NotBlank(message = "图片链接key不能为空")
    @Size(min = 1, max = 200, message = "图片链接key长度需为1-200个字符")
    @Schema(description = "图片链接key", example = "img/2026/pic.png", requiredMode = Schema.RequiredMode.REQUIRED)
    private String imgKey;

    @Min(value = 0, message = "排序不能小于0")
    @Schema(description = "排序号；新增时不传默认为 0，修改时不传则保留原值", example = "0")
    private Integer seq;

    @Schema(description = "开始有效时间；新增时不传默认取当前时间，修改时不传则保留原值；"
            + "与结束有效时间同时传入时不得晚于结束有效时间",
            example = "2026-01-01 00:00:00", requiredMode = Schema.RequiredMode.NOT_REQUIRED)
    @JsonFormat(pattern = "yyyy-MM-dd HH:mm:ss")
    private LocalDateTime startTime;

    @Schema(description = "结束有效时间；新增时不传默认取当前时间起一个月后，修改时不传则保留原值；"
            + "与开始有效时间同时传入时不得早于开始有效时间",
            example = "2026-12-31 23:59:59", requiredMode = Schema.RequiredMode.NOT_REQUIRED)
    @JsonFormat(pattern = "yyyy-MM-dd HH:mm:ss")
    private LocalDateTime endTime;

    /**
     * 起止有效时间的先后校验，仅参与 Bean Validation，不作为请求字段暴露
     *
     * @return 未同时传入或开始时间不晚于结束时间时返回 true
     */
    @AssertTrue(message = "开始有效时间不得晚于结束有效时间")
    @JsonIgnore
    @Schema(hidden = true)
    public boolean isTimeRangeValid() {
        return startTime == null || endTime == null || !startTime.isAfter(endTime);
    }
}
