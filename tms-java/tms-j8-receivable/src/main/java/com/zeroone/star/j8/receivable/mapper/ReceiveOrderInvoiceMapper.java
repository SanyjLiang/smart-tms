package com.zeroone.star.j8.receivable.mapper;

import com.baomidou.mybatisplus.core.mapper.BaseMapper;
import com.baomidou.mybatisplus.core.metadata.IPage;
import com.zeroone.star.j8.receivable.entity.ReceiveOrderInvoiceDO;
import com.zeroone.star.project.query.j8.receivable.InvoiceQuery;
import com.zeroone.star.project.vo.j8.receivable.InvoiceVO;
import org.apache.ibatis.annotations.Mapper;
import org.apache.ibatis.annotations.Param;

import java.util.List;

/**
 * <p>
 * 描述：开票信息 Mapper
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author Java组
 * @version 1.0.0
 */
@Mapper
public interface ReceiveOrderInvoiceMapper extends BaseMapper<ReceiveOrderInvoiceDO> {

    /**
     * 分页查询开票列表（关联收款单取收款单号）
     * <p>只查列表需要的列，不使用 select *</p>
     *
     * @param page  分页参数
     * @param query 查询条件
     * @return 分页结果
     */
    IPage<InvoiceVO> selectInvoicePage(IPage<InvoiceVO> page, @Param("query") InvoiceQuery query);

    /**
     * 批量作废开票记录
     *
     * @param ids    开票记录ID集合
     * @param reason 作废原因
     * @param userId 操作人ID
     * @param userName 操作人姓名
     * @return 影响行数
     */
    int voidByIds(@Param("ids") List<Long> ids,
                  @Param("reason") String reason,
                  @Param("userId") Long userId,
                  @Param("userName") String userName);
}
