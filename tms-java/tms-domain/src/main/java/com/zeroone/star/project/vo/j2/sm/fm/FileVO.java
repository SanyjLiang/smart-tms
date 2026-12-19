package com.zeroone.star.project.vo.j2.sm.fm;

import com.fasterxml.jackson.annotation.JsonFormat;
import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

import java.time.LocalDateTime;

/**
 * 列表需要的文件数据
 */
@Schema(description = "文件列表显示对象")
@Data
public class FileVO {
    @Schema(description = "文件编号", example = "1")
    private Long fileId;

    /**
     * 文件分类
     * <ul>
     *     <li>1-通用（pu/common/）</li>
     *     <li>2-货主相关（pr/shipper/）</li>
     *     <li>3-司机（pr/driver/）</li>
     *     <li>4-车辆（pr/vehicle/）</li>
     *     <li>5-挂车（pr/bracket/）</li>
     *     <li>6-车队（pr/fleet/）</li>
     *     <li>7-合同（pr/contract/）</li>
     *     <li>8-通知/公告（pr/notice/）</li>
     *     <li>9-运单凭证（pr/waybill-voucher/）</li>
     *     <li>10-付款单（pr/pay-order/）</li>
     *     <li>11-收款单（pr/receive-order/）</li>
     *     <li>12-帮助中心（pr/help-doc/）</li>
     *     <li>13-意见反馈（pr/feedback/）</li>
     *     <li>14-保险（pr/insurance/）</li>
     *     <li>15-车辆费用（pr/vehicle-cost/）</li>
     *     <li>16-订单（pr/order/）</li>
     *     <li>17-固定资产（pr/fixed-asset/）</li>
     *     <li>18-低值易耗品（pr/consumables/）</li>
     *     <li>19-移动APP（pr/mobile_app/）</li>
     *     <li>20-自有车（pr/car-cost/）</li>
     * </ul>
     */
    @Schema(description = "文件分类", example = "1")
    private Integer folderType;

    @Schema(description = "文件名", example = "company")
    private String fileName;

    @Schema(description = "文件大小（单位：字节）", example = "102400")
    private Integer fileSize;

    @Schema(description = "文件类型", example = "JPG")
    private String fileType;

    @Schema(description = "文件存储标识", example = "pu/common/8f3a1c.png")
    private String fileKey;

    @Schema(description = "创建人编号", example = "1")
    private Long creatorId;

    @Schema(description = "创建人名称", example = "admin")
    private String creatorName;

    @JsonFormat(pattern = "yyyy-MM-dd HH:mm:ss", timezone = "GMT+8")
    @Schema(description = "创建时间", example = "2026-11-18 10:00:00")
    private LocalDateTime createTime;
}
