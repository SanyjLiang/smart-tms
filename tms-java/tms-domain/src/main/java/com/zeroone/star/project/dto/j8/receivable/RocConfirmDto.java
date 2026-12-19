package com.zeroone.star.project.dto.j8.receivable;


import com.fasterxml.jackson.annotation.JsonFormat;
import com.fasterxml.jackson.annotation.OptBoolean;
import com.zeroone.star.project.dto.FileDTO;
import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.NotNull;
import jakarta.validation.constraints.Positive;
import lombok.Data;
import org.springframework.format.annotation.DateTimeFormat;

import java.util.Date;
import java.util.List;

/**
 * <p>
 * 描述： 确认核算类型DTO
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author 影
 * @version 1.0.0
 */
@Data
@Schema(description = "确认核算类型DTO")
public class RocConfirmDto {

    @Schema(description = "收款单ID", example = "1", requiredMode = Schema.RequiredMode.REQUIRED)
    @NotNull(message = "收款单ID不能为空")
    @Positive(message = "收款单ID必须为正数")
    private Long receiveOrderId;

    @Schema(description = "核算时间", type = "string", format = "date", example = "2026-03-28", requiredMode = Schema.RequiredMode.REQUIRED)
    @JsonFormat(pattern = "yyyy-MM-dd", timezone = "GMT+8", lenient = OptBoolean.FALSE)
    @DateTimeFormat(pattern = "yyyy-MM-dd")
    @NotNull(message = "核算时间不能为空")
    private Date confirmTime;


    @Schema(description = "核算凭证数组（先调 /support/file/upload 上传；落库取第一个文件的 url）",
            example = "[{\"url\":\"group1/M00/00/00/demo.jpg\",\"name\":\"凭证.jpg\",\"size\":102400}]")
    private List<FileDTO> attachment;

}
