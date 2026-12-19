package com.zeroone.star.project.vo.j5.shipper.zzh;

import com.fasterxml.jackson.annotation.JsonFormat;
import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;
import org.springframework.format.annotation.DateTimeFormat;

import java.math.BigDecimal;
import java.util.Date;

/**
 * 描述：货主列表行数据（条件+分页）
 * @author j5-zzh
 * @version 1.0.0
 */
@Data
@Schema(description = "货主列表行数据")
public class ShipperListVO {

    @Schema(description = "货主id（行操作：编辑/删除/批量操作定位用）")
    private Long shipperId;

    @Schema(description = "货主简称", example = "易迅科技")
    private String shortName;

    @Schema(description = "货主名称", example = "易迅科技有限公司")
    private String consignor;

    @Schema(description = "所在地区", example = "华东")
    private String area;

    @Schema(description = "货主类型：0企业 1个人", example = "0")
    private Integer shipperNature;

    @Schema(description = "校验状态", example = "1")
    private Integer verifyFlag;

    @Schema(description = "标签")
    private Integer tagType;

    @Schema(description = "等级")
    private Integer grade;

    @Schema(description = "业务关系")
    private Integer shipperType;

    @Schema(description = "税点", example = "9")
    private BigDecimal taxPoint;

    @Schema(description = "业务负责人姓名", example = "张波")
    private String managerName;

    @Schema(description = "客服负责人姓名")
    private String customerServiceName;

    @Schema(description = "最近跟进记录")
    private String trackContent;

    @JsonFormat(pattern = "yyyy-MM-dd HH:mm:ss", timezone = "GMT+8")
    @DateTimeFormat(pattern = "yyyy-MM-dd HH:mm:ss")
    @Schema(description = "最近跟进时间", example = "2026-03-26 17:27:28")
    private Date trackTime;

    @Schema(description = "审核状态：1待审核 2审核通过 3审核驳回", example = "2")
    private Integer auditStatus;

    @Schema(description = "创建人", example = "1024qkj")
    private String createUserName;

    @JsonFormat(pattern = "yyyy-MM-dd HH:mm:ss", timezone = "GMT+8")
    @DateTimeFormat(pattern = "yyyy-MM-dd HH:mm:ss")
    @Schema(description = "创建时间", example = "2026-03-26 17:27:28")
    private Date createTime;

    @Schema(description = "联系人电话", example = "13800138000")
    private String contactPhone;

    @Schema(description = "订单数量", example = "10")
    private Integer orderCount;

}
