package com.zeroone.star.project.dto.j5.ap.straw;

import com.fasterxml.jackson.annotation.JsonFormat;
import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.NotNull;
import lombok.Data;
import org.springframework.format.annotation.DateTimeFormat;

import java.util.Date;
import java.util.List;

/**
 * <p>
 * 描述：支付订单DTO
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author StrawBery
 * @version 1.0.0
 */
@Data
public class PayOrderDTO {
    @Schema(description = "付款单编号列表", example = "[\"202307040001\", \"202307040002\"]",
            requiredMode = Schema.RequiredMode.REQUIRED)
    @NotNull(message = "付款单编号列表不能为空")
    private List<String> orderNumbers;


    //TODO 待确认前端传递有关银行的信息是否是银行ID，按理说前端不知道银行ID
    @Schema(description = "银行ID", example = "1001", requiredMode = Schema.RequiredMode.REQUIRED)
    @NotNull(message = "银行ID不能为空")
    private Long bankId;


    @Schema(description = "资金流水号", example = "202307040001")
    private String sequenceCode;


    //TODO 确认附件的类型，目前暂时用String代替
    @Schema(description = "付款附件", example = "附件")
    private String attachment;


    @Schema(description = "支付时间", example = "2023-07-04 12:34:56",
            requiredMode = Schema.RequiredMode.REQUIRED)
    @NotNull(message = "支付时间不能为空")
    @JsonFormat(pattern = "yyyy-MM-dd HH:mm:ss", timezone = "GMT+8")
    @DateTimeFormat(pattern = "yyyy-MM-dd HH:mm:ss")
    private Date payTime;
}
