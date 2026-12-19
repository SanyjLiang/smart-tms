package com.zeroone.star.project.vo.j5.shipper;

import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;
import org.apache.fesod.sheet.annotation.ExcelProperty;

/**
 * <p>
 * 描述：货主导出数据对象，一行对应一条货主档案，字段顺序即为 Excel 列顺序
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author j5-kznf
 * @version 1.0.0
 */
@Data
@Schema(description = "货主导出数据")
public class ShipperExportVO {
    @ExcelProperty("货主简称")
    @Schema(description = "货主简称", example = "才寻鲲")
    private String shortName;

    @ExcelProperty("货主名称")
    @Schema(description = "货主名称", example = "深圳市才寻鲲物流有限公司")
    private String consignor;

    @ExcelProperty("所属公司")
    @Schema(description = "所属公司", example = "智运物流")
    private String enterpriseName;

    @ExcelProperty("所在地区")
    @Schema(description = "所在地区", example = "广东省深圳市")
    private String area;

    @ExcelProperty("货主类型")
    @Schema(description = "货主类型：0企业 1个人", example = "企业")
    private String shipperNatureDesc;

    @ExcelProperty("联系人名称")
    @Schema(description = "默认联系人名称", example = "王五")
    private String contactName;

    @ExcelProperty("联系人电话")
    @Schema(description = "默认联系人电话", example = "13800138000")
    private String contactPhone;

    @ExcelProperty("校验状态")
    @Schema(description = "校验状态：0待校验 1已校验", example = "已校验")
    private String verifyFlag;

    @ExcelProperty("标签")
    @Schema(description = "标签", example = "重要客户")
    private String tagTypeDesc;

    @ExcelProperty("等级")
    @Schema(description = "等级", example = "A级")
    private String gradeDesc;

    @ExcelProperty("业务关系")
    @Schema(description = "业务关系：0客户 1工厂", example = "客户")
    private String shipperTypeDesc;

    @ExcelProperty("业务负责人")
    @Schema(description = "业务负责人", example = "张三")
    private String managerPrincipal;

    @ExcelProperty("客服负责人")
    @Schema(description = "客服负责人", example = "李四")
    private String customerServicePrincipal;

    @ExcelProperty("最近跟进记录")
    @Schema(description = "最近跟进记录", example = "客户有意向增加发运量")
    private String lastTrackContent;

    @ExcelProperty("最近跟进时间")
    @Schema(description = "最近跟进时间，格式 yyyy-MM-dd HH:mm:ss", example = "2026-03-01 10:00:00")
    private String lastTrackTime;

    @ExcelProperty("审核状态")
    @Schema(description = "审核状态：1待审核 2审核通过 3审核驳回", example = "审核通过")
    private String auditStatus;

    @ExcelProperty("创建人")
    @Schema(description = "创建人", example = "张三")
    private String createUserName;

    @ExcelProperty("创建时间")
    @Schema(description = "创建时间，格式 yyyy-MM-dd HH:mm:ss", example = "2026-01-01 09:00:00")
    private String createTime;
}