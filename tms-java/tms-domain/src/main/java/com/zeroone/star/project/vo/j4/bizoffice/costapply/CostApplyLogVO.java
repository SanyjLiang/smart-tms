package com.zeroone.star.project.vo.j4.bizoffice.costapply;

import com.fasterxml.jackson.annotation.JsonFormat;
import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;
import org.springframework.format.annotation.DateTimeFormat;

import java.util.Date;

/**
 * <p>
 * 费用申请操作记录VO
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author MaxEliott
 * @Version 1.0.0
 */

@Data
@Schema(description = "费用申请操作记录VO")
public class CostApplyLogVO {
    @Schema(description = "操作时间")
    @JsonFormat(pattern = "yyyy-MM-dd HH:mm:ss", timezone = "GMT+8")
    @DateTimeFormat(pattern = "yyyy-MM-dd HH:mm:ss")
    private Date operateTime;

    @Schema(description = "用户名称（操作人）")
    private String operateUserName;

    @Schema(description = "IP地址")
    private String ip;

    @Schema(description = "客户端信息")
    private String client;

    @Schema(description = "操作类型")
    private String operateType;

    @Schema(description = "操作内容")
    private String operateContent;
}

