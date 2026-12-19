package com.zeroone.star.project.vo.j9.waybill;

import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

import java.math.BigDecimal;
import java.time.LocalDateTime;
import java.util.List;

/**
 * 运单凭证显示对象。
 * 对应数据库表 ——> t_waybill_voucher
 */
@Data
@Schema(description = "运单凭证显示对象")
public class WaybillVoucherVO {

    @Schema(description = "凭证id", example = "1")
    private Long waybillVoucherId;

    @Schema(description = "运单id", example = "1")
    private Long waybillId;

    @Schema(description = "凭证类型 1装货 2卸货", example = "1")
    private Integer type;

    @Schema(description = "凭证附件", example = "https://oss.example.com/voucher/attach.jpg")
    private List<WaybillAttachmentVO> attachment;

    @Schema(description = "人车合影", example = "https://oss.example.com/voucher/scene.jpg")
    private List<WaybillAttachmentVO> sceneAttachment;

    @Schema(description = "磅单", example = "https://oss.example.com/voucher/pound.jpg")
    private List<WaybillAttachmentVO> poundListAttachment;

    @Schema(description = "磅单重量", example = "28.500")
    private BigDecimal poundListQuantity;

    @Schema(description = "位置", example = "河南省洛阳市新安县")
    private String location;

    @Schema(description = "经度", example = "112.454041")
    private BigDecimal longitude;

    @Schema(description = "纬度", example = "34.619906")
    private BigDecimal latitude;

    @Schema(description = "地区code", example = "410300")
    private String adcode;

    @Schema(description = "创建人ID", example = "1")
    private Long createUserId;

    @Schema(description = "创建人名称", example = "张三")
    private String createUserName;

    @Schema(description = "创建人类型", example = "1")
    private Integer createUserType;

    @Schema(description = "创建人类型描述", example = "调度员")
    private String createUserTypeDesc;

    @Schema(description = "创建时间", example = "2026-11-19 09:00:00")
    private LocalDateTime createTime;
}
