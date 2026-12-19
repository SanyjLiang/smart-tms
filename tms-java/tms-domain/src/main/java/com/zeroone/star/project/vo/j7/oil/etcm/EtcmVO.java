package com.zeroone.star.project.vo.j7.oil.etcm;

import com.fasterxml.jackson.annotation.JsonFormat;
import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Getter;
import lombok.Setter;
import lombok.ToString;
import org.springframework.format.annotation.DateTimeFormat;

import java.util.Date;
@Getter
@Setter
@ToString
public class EtcmVO {
    @Schema(description = "ID", example = "1", requiredMode = Schema.RequiredMode.REQUIRED)
    private Long etcId;
    @Schema(description = "ETC卡号", example = "1234567890", requiredMode = Schema.RequiredMode.REQUIRED)
    private String etcNo;
    @Schema(description = "持卡人", example = "1", requiredMode = Schema.RequiredMode.REQUIRED)
    private String driverName;
    @Schema(description = "持卡车牌号", example = "1", requiredMode = Schema.RequiredMode.REQUIRED)
    private String vehicleNumber;
    @Schema(description = "禁用状态(0:正常,1:禁用)", example = "0", requiredMode = Schema.RequiredMode.REQUIRED)
    private Boolean disabledFlag;
    @Schema(description = "创建人", example = "张三", requiredMode = Schema.RequiredMode.REQUIRED)
    private String actualName;
    @Schema(description = "创建时间", example = "2023-04-01 12:00:00", requiredMode = Schema.RequiredMode.REQUIRED)
    @JsonFormat(pattern = "yyyy-MM-dd HH:mm:ss", timezone = "GMT+8")
    @DateTimeFormat(pattern = "yyyy-MM-dd HH:mm:ss")
    private Date createTime;
}
