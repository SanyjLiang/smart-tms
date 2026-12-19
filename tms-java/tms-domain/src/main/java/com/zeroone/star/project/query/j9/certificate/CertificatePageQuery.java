package com.zeroone.star.project.query.j9.certificate;

import com.fasterxml.jackson.annotation.JsonAlias;
import com.fasterxml.jackson.annotation.JsonIgnore;
import com.zeroone.star.project.query.PageQuery;
import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.AssertTrue;
import jakarta.validation.constraints.Max;
import jakarta.validation.constraints.Min;
import jakarta.validation.constraints.Size;
import lombok.Data;
import lombok.EqualsAndHashCode;
import org.springframework.format.annotation.DateTimeFormat;

import java.time.LocalDate;

/**
 * 到期证件分页查询参数
 * 对应表：t_expired_certificate
 */
@Data
@EqualsAndHashCode(callSuper = true)
@Schema(description = "到期证件分页查询参数")
public class CertificatePageQuery extends PageQuery {

    /**
     * 初始化分页默认值。
     * 父类 pageIndex/pageSize 是基本类型 long，请求里不传时值为 0，会被父类 @Min(1) 判成非法参数，
     * 所以这里给一个可用默认值（与 OrderPageQuery 保持一致：第 1 页、每页 10 条）。
     */
    public CertificatePageQuery() {
        setPageIndex(1);
        setPageSize(10);
    }

    /**
     * 接收查询页码，兼容前端使用的 pageNum 字段名。
     * 公共父类字段叫 pageIndex，前端传的是 pageNum，这里用 @JsonAlias 做映射。
     *
     * @param pageIndex 查询页码
     */
    @Override
    @JsonAlias("pageNum")
    public void setPageIndex(long pageIndex) {
        super.setPageIndex(pageIndex);
    }

    @Schema(description = "关键字：匹配模块业务名称或备注", example = "豫CA233S")
    @Size(max = 50, message = "搜索词最多50字符")
    private String searchWord;

    @Schema(description = "到期时间-开始", example = "2026-11-01")
    @DateTimeFormat(iso = DateTimeFormat.ISO.DATE)
    private LocalDate startDate;

    @Schema(description = "到期时间-结束", example = "2026-12-31")
    @DateTimeFormat(iso = DateTimeFormat.ISO.DATE)
    private LocalDate endDate;

    @Schema(description = "所属模块：1-司机模块，2-货主模块，3-车辆模块，4-挂车模块", example = "3")
    @Min(value = 1, message = "所属模块只能是1~4")
    @Max(value = 4, message = "所属模块只能是1~4")
    private Integer moduleType;

    @Schema(description = "证件类型：1-身份证，2-驾驶证，3-车辆行驶证，4-从业资格证，5-挂车行驶证，"
            + "6-货主合同，7-司机合同，8-商业险，9-交强险，10-道路运输许可证，11-挂靠企业道运证",
            example = "8")
    @Min(value = 1, message = "证件类型只能是1~11")
    @Max(value = 11, message = "证件类型只能是1~11")
    private Integer type;

    @Schema(description = "到期状态：0-已到期，3-3天内到期，7-7天内到期，15-15天内到期，"
            + "30-30天内到期，99-未到期", example = "99")
    private Integer status;

    /**
     * 每页条数上限。
     *
     * <p>父类 PageQuery 的 pageSize 只有 {@code @Min(1)}，没有上限。
     * 如果前端（或直接调接口的人）传 pageSize=100000，MyBatis-Plus 会生成
     * {@code LIMIT 100000} 把整表拉出来，既有内存/带宽风险，也会拖慢数据库。
     * 这里用一个宽松的上限兜住，正常翻页用不到 200。</p>
     */
    private static final long MAX_PAGE_SIZE = 200L;

    /** 到期时间区间开始不能晚于结束。 */
    @JsonIgnore
    @Schema(hidden = true)
    @AssertTrue(message = "到期时间开始不能晚于结束")
    public boolean isExpiredDatesOrdered() {
        return startDate == null || endDate == null || !startDate.isAfter(endDate);
    }

    /** 每页条数不能超过上限。 */
    @JsonIgnore
    @Schema(hidden = true)
    @AssertTrue(message = "每页条数不能超过200")
    public boolean isPageSizeWithinLimit() {
        return getPageSize() <= MAX_PAGE_SIZE;
    }
}
