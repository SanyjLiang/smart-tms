package com.zeroone.star.project.query.j5.ap;

import com.fasterxml.jackson.annotation.JsonFormat;
import com.zeroone.star.project.query.PageQuery;
import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;
import org.springframework.format.annotation.DateTimeFormat;

import java.time.LocalDate;

@Data
@Schema(description = "条件分页查询付款单请求参数")
public class GetApPageListQuery extends PageQuery {
    @Schema(description = "司机姓名",example = "张三")
    private String driverName;
    @Schema(description = "车辆",example = "京A12345")
    private String vehicleNo;
    @Schema(description = "车队")
    private String fleetName;
    @Schema(description = "货主",example = "速运科技")
    private String shipperName;
    @Schema(description = "关键字(付款单号/运单号/箱号/备注)")
    private String keyword;
    @Schema(description = "运单号(多个以逗号分隔)")
    private String waybillNumber;
    @Schema(description = "创建人")
    private String createUser;
    @JsonFormat(pattern = "yyyy-MM-dd", timezone = "GMT+8")
    @DateTimeFormat(pattern = "yyyy-MM-dd")
    @Schema(description = "创建开始时间")
    private LocalDate createStartTime;
    @JsonFormat(pattern = "yyyy-MM-dd", timezone = "GMT+8")
    @DateTimeFormat(pattern = "yyyy-MM-dd")
    @Schema(description = "创建结束时间")
    private LocalDate createEndTime;
    @JsonFormat(pattern = "yyyy-MM-dd", timezone = "GMT+8")
    @DateTimeFormat(pattern = "yyyy-MM-dd")
    @Schema(description = "支付开始时间")
    private LocalDate payStartTime;
    @JsonFormat(pattern = "yyyy-MM-dd", timezone = "GMT+8")
    @DateTimeFormat(pattern = "yyyy-MM-dd")
    @Schema(description = "支付结束时间")
    private LocalDate payEndTime;
}
