package com.zeroone.star.project.vo.j2.sl.ol;

import com.fasterxml.jackson.annotation.JsonFormat;
import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

import java.io.Serializable;
import java.time.LocalDateTime;

/**
 * <p>
 * 描述：操作日志列表显示对象
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author ZhangZikun6666
 * @version 1.0.0
 */
@Schema(description = "操作日志列表显示对象")
@Data
public class OperatorLogVO implements Serializable {
    /**
     * 操作日志主键ID
     */
    @Schema(description = "操作日志主键ID", example = "35085", requiredMode = Schema.RequiredMode.REQUIRED)
    private Long operateLogId;

    /**
     * 操作人ID
     */
    @Schema(description = "操作人ID", example = "1009", requiredMode = Schema.RequiredMode.REQUIRED)
    private Long operateUserId;

    /**
     * 操作人名称
     */
    @Schema(description = "操作人名称", example = "王建国", requiredMode = Schema.RequiredMode.REQUIRED)
    private String operateUserName;

    /**
     * 操作模块
     */
    @Schema(description = "操作模块", example = "合同类型")
    private String module;

    /**
     * 请求路径
     */
    @Schema(description = "请求路径", example = "/api/contract/type/save")
    private String url;

    /**
     * 请求结果 0失败 1成功
     */
    @Schema(description = "请求结果 0失败 1成功", example = "1")
    private Integer successFlag;

    /**
     * 操作时间
     */
    @Schema(description = "操作时间", example = "2026-10-14 08:58:02", requiredMode = Schema.RequiredMode.REQUIRED)
    @JsonFormat(pattern = "yyyy-MM-dd HH:mm:ss")
    private LocalDateTime createTime;
}
