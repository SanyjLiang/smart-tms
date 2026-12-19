package com.zeroone.star.j8.receivable.service.impl;

import com.baomidou.mybatisplus.core.metadata.IPage;
import com.baomidou.mybatisplus.extension.plugins.pagination.Page;
import com.baomidou.mybatisplus.extension.service.impl.ServiceImpl;
import com.zeroone.star.j8.receivable.entity.TReceiveOrder;
import com.zeroone.star.j8.receivable.mapper.TReceiveOrderMapper;
import com.zeroone.star.j8.receivable.service.ITReceiveOrderService;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.query.j8.receivable.ReceiveOrderQuery;
import com.zeroone.star.project.vo.j8.receivable.TotalVerificationVO;
import com.zeroone.star.project.vo.j8.receivable.VerificationVO;
import org.springframework.stereotype.Service;

import java.math.BigDecimal;

/**
 * <p>
 * 收款单 服务实现类
 * </p>
 *
 * @author wumeng
 * @since 2026-11-25
 */
@Service
public class TReceiveOrderServiceImpl extends ServiceImpl<TReceiveOrderMapper, TReceiveOrder>
        implements ITReceiveOrderService {

    private static final long MAX_PAGE_SIZE = 100L;

    @Override
    public PageDTO<VerificationVO> queryPage(ReceiveOrderQuery query) {
        ReceiveOrderQuery q = query == null ? new ReceiveOrderQuery() : query;

        long pageIndex = q.getPageIndex() < 1 ? 1L : q.getPageIndex();
        long pageSize = q.getPageSize() < 1 ? 10L : Math.min(q.getPageSize(), MAX_PAGE_SIZE);

        Page<VerificationVO> page = new Page<>(pageIndex, pageSize);
        IPage<VerificationVO> result = baseMapper.selectVerificationPage(page, q);

        PageDTO<VerificationVO> dto = new PageDTO<>();
        dto.setPageIndex(result.getCurrent());
        dto.setPageSize(result.getSize());
        dto.setTotal(result.getTotal());
        dto.setPages(result.getPages());
        dto.setRows(result.getRecords());
        return dto;
    }

    @Override
    public TotalVerificationVO stat(ReceiveOrderQuery query) {
        ReceiveOrderQuery q = query == null ? new ReceiveOrderQuery() : query;
        TotalVerificationVO vo = baseMapper.selectVerificationStat(q);
        if (vo == null) {
            vo = new TotalVerificationVO();
        }
        vo.setTotalReceivables(zeroIfNull(vo.getTotalReceivables()));
        vo.setWrittenOffAmount(zeroIfNull(vo.getWrittenOffAmount()));
        vo.setUnwrittenOffAmount(zeroIfNull(vo.getUnwrittenOffAmount()));
        vo.setOverdueAmount(zeroIfNull(vo.getOverdueAmount()));
        return vo;
    }

    private BigDecimal zeroIfNull(BigDecimal value) {
        return value == null ? BigDecimal.ZERO.setScale(4) : value;
    }
}
