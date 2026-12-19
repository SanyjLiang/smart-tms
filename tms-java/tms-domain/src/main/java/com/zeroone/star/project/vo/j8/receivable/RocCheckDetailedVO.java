package com.zeroone.star.project.vo.j8.receivable;

import com.fasterxml.jackson.annotation.JsonFormat;
import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;
import org.springframework.format.annotation.DateTimeFormat;

import java.math.BigDecimal;
import java.util.Date;

/**
 * <p>
 * 描述： 导出对账明细的VO
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author 影
 * @version 1.0.0
 */

@Schema(description = "导出对账明细VO")
@Data
public class RocCheckDetailedVO {

    @Schema(description = "运单号", example = "TYD202603280028", requiredMode = Schema.RequiredMode.REQUIRED)
    private String waybillId;

    @Schema(description = "起运地", example = "河南省洛阳市", requiredMode = Schema.RequiredMode.REQUIRED)
    private String containerLocation;

    @Schema(description = "到达地", example = "北京市北京城区", requiredMode = Schema.RequiredMode.REQUIRED)
    private String receiveAddress;

    @Schema(description = "运输工具牌号", example = "京A88888", requiredMode = Schema.RequiredMode.REQUIRED)
    private String vehicleNumber;

    @Schema(description = "运输货物名称", example = "器材", requiredMode = Schema.RequiredMode.REQUIRED)
    private  String goodsName;

    @Schema(description = "计算方式", example = "车", requiredMode = Schema.RequiredMode.REQUIRED)
    private String goodsUnit;

    @Schema(description = "结算数量", example = "1", requiredMode = Schema.RequiredMode.REQUIRED)
    private Integer goodsQuantity;

    @Schema(description = "运输费", example = "8800", requiredMode = Schema.RequiredMode.REQUIRED)
    private BigDecimal carCostAmount;

    @Schema(description = "税率", example = "9.00%", requiredMode = Schema.RequiredMode.REQUIRED)
    private BigDecimal taxPoint;

    @Schema(description = "税额", example = "792", requiredMode = Schema.RequiredMode.REQUIRED)
    private BigDecimal taxAmount;

    @Schema(description = "司机", example = "成昆", requiredMode = Schema.RequiredMode.REQUIRED)
    private String driverName;

    @Schema(description = "车队长", example = "张三", requiredMode = Schema.RequiredMode.REQUIRED)
    private String captainName;

    @Schema(description = "开户名", example = "成昆", requiredMode = Schema.RequiredMode.REQUIRED)
    private String accountName;

    @Schema(description = "装货时间", example = "2026-03-28 02:45:42", requiredMode = Schema.RequiredMode.REQUIRED)
    @JsonFormat(pattern = "yyyy-MM-dd HH:mm:ss",timezone = "GMT+8")
    @DateTimeFormat(pattern = "yyyy-MM-dd HH:mm:ss")
    private Date loadTime;

    @Schema(description = "卸货时间", example = "2026-03-28 02:45:42", requiredMode = Schema.RequiredMode.REQUIRED)
    @JsonFormat(pattern = "yyyy-MM-dd HH:mm:ss",timezone = "GMT+8")
    @DateTimeFormat(pattern = "yyyy-MM-dd HH:mm:ss")
    private Date unloadTime;

    @Schema(description = "创建时间", example = "2026-03-28 02:45:42", requiredMode = Schema.RequiredMode.REQUIRED)
    @JsonFormat(pattern = "yyyy-MM-dd HH:mm:ss",timezone = "GMT+8")
    @DateTimeFormat(pattern = "yyyy-MM-dd HH:mm:ss")
    private Date createTime;

    @Schema(description = "创建人", example = "李四", requiredMode = Schema.RequiredMode.REQUIRED)
    private String createUserName;



}
