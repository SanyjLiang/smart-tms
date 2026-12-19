package com.zeroone.star.project.dto.j2.sl.cl;

import com.fasterxml.jackson.databind.annotation.JsonSerialize;
import com.fasterxml.jackson.databind.ser.std.ToStringSerializer;
import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;
import lombok.EqualsAndHashCode;

import java.time.LocalDateTime;

/**
 * <p>描述：更新日志传输对象</p>
 *
 * @author 你的名字
 * @version 1.0.0
 */
@Data
@EqualsAndHashCode(callSuper = true)
@Schema(description = "更新日志")
public class ChangeLogDTO extends ChangeLogAddDTO {

    @Schema(description = "更新日志ID", example = "1847362512345678901")
    @JsonSerialize(using = ToStringSerializer.class)
    private Long changeLogId;

    @Schema(description = "创建时间")
    private LocalDateTime createTime;

    @Schema(description = "更新时间")
    private LocalDateTime updateTime;
}
