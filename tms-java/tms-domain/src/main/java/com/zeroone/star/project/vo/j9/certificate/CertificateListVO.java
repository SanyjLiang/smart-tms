package com.zeroone.star.project.vo.j9.certificate;

import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

import java.time.LocalDate;
import java.time.LocalDateTime;

/**
 * 到期证件列表项
 * 对应表：t_expired_certificate
 */
@Data
@Schema(description = "到期证件列表项")
public class CertificateListVO {

    @Schema(description = "到期证件ID", example = "12")
    private Long id;

    @Schema(description = "所属模块：1-司机模块，2-货主模块，3-车辆模块，4-挂车模块", example = "3")
    private Integer moduleType;

    @Schema(description = "所属模块业务ID", example = "1001")
    private Long moduleId;

    @Schema(description = "所属模块业务名称（车牌号、司机姓名等）", example = "豫CA233S")
    private String moduleName;

    @Schema(description = "证件类型：1-身份证，2-驾驶证，3-车辆行驶证，4-从业资格证，5-挂车行驶证，"
            + "6-货主合同，7-司机合同，8-商业险，9-交强险，10-道路运输许可证，11-挂靠企业道运证",
            example = "8")
    private Integer type;

    @Schema(description = "到期状态：0-已到期，3-3天内到期，7-7天内到期，15-15天内到期，"
            + "30-30天内到期，99-未到期", example = "99")
    private Integer status;

    @Schema(description = "到期时间", example = "2026-12-31")
    private LocalDate expiredTime;

    @Schema(description = "备注", example = "商业险到期前提醒")
    private String remark;

    @Schema(description = "创建时间", example = "2026-11-19 09:00:00")
    private LocalDateTime createTime;

    @Schema(description = "更新时间", example = "2026-11-19 09:00:00")
    private LocalDateTime updateTime;
}
