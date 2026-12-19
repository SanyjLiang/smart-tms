package com.zeroone.star.tmsShipper.service.InvoicingServices;

import com.baomidou.mybatisplus.core.toolkit.Wrappers;
import com.zeroone.star.project.dto.j5.shipper.InvoiceDTO;
import com.zeroone.star.project.dto.j5.shipper.jia.ModifyInvoiceDTO;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j5.shipper.InvoiceVO;
import com.zeroone.star.tmsShipper.entity.ShipperInvoice;
import com.zeroone.star.tmsShipper.entity.TReceiveOrderInvoice;
import com.zeroone.star.tmsShipper.mapper.ShipperInvoiceMapper;
import com.zeroone.star.tmsShipper.mapper.jiamapper.TReceiveOrderInvoiceMapper;
import jakarta.annotation.Resource;
import org.springframework.beans.BeanUtils;
import org.springframework.stereotype.Service;
import org.springframework.util.StringUtils;

import java.util.List;

/**
 * <p>
 * 描述：开票管理服务
 * </p>
 *
 * @author jia
 * @since 2026-11-24
 */
@Service
public class InvoicingService {

    @Resource
    private TReceiveOrderInvoiceMapper receiveOrderInvoiceMapper;

    @Resource
    private ShipperInvoiceMapper shipperInvoiceMapper;

    /**
     * 修改开票信息
     *
     * @param modifyInvoiceDTO 修改开票参数
     * @return 影响的行数
     */
    public Integer modifyInvoice(ModifyInvoiceDTO modifyInvoiceDTO) {
        TReceiveOrderInvoice entity = new TReceiveOrderInvoice();
        BeanUtils.copyProperties(modifyInvoiceDTO, entity);
        return receiveOrderInvoiceMapper.updateById(entity);
    }

    /**
     * 批量删除开票信息
     *
     * @param invoiceIdList 开票信息ID集合
     * @return 影响的行数
     */
    public Integer deleteInvoices(List<Long> invoiceIdList) {
        if (invoiceIdList == null || invoiceIdList.isEmpty()) {
            return 0;
        }
        return receiveOrderInvoiceMapper.deleteByIds(invoiceIdList);
    }

    /**
     * 获取开票列表（t_shipper_invoice，按创建时间倒序，逻辑删除的数据由 MP 自动过滤）
     *
     * @return 开票信息列表
     */
    public JsonVO<List<InvoiceVO>> getInvoiceList() {
        List<ShipperInvoice> invoiceList = shipperInvoiceMapper.selectList(
                Wrappers.<ShipperInvoice>lambdaQuery()
                        .orderByDesc(ShipperInvoice::getCreateTime)
                        .orderByDesc(ShipperInvoice::getInvoiceId));
        List<InvoiceVO> voList = invoiceList.stream().map(this::toInvoiceVO).toList();
        return JsonVO.success(voList);
    }

    /**
     * 新增开票信息
     *
     * @param invoiceDTO 开票信息
     * @return 新增记录的开票信息ID
     */
    public JsonVO<Long> insertInvoice(InvoiceDTO invoiceDTO) {
        if (invoiceDTO == null) {
            return JsonVO.fail("开票信息不能为空");
        }
        if (invoiceDTO.getShipperId() == null) {
            return JsonVO.fail("往来机构ID不能为空");
        }
        if (!StringUtils.hasText(invoiceDTO.getInvoiceName())) {
            return JsonVO.fail("开票抬头不能为空");
        }
        if (!StringUtils.hasText(invoiceDTO.getInvoiceNo())) {
            return JsonVO.fail("纳税人识别号不能为空");
        }

        // 同一货主下纳税人识别号不允许重复
        Long sameCount = shipperInvoiceMapper.selectCount(
                Wrappers.<ShipperInvoice>lambdaQuery()
                        .eq(ShipperInvoice::getShipperId, invoiceDTO.getShipperId())
                        .eq(ShipperInvoice::getInvoiceNo, invoiceDTO.getInvoiceNo()));
        if (sameCount != null && sameCount > 0) {
            return JsonVO.fail("该货主已存在相同纳税人识别号的开票信息");
        }

        ShipperInvoice entity = new ShipperInvoice();
        BeanUtils.copyProperties(invoiceDTO, entity);
        // ID 与审计字段由数据库/自动填充生成，忽略前端传入值
        entity.setInvoiceId(null);
        entity.setCreateTime(null);
        entity.setUpdateTime(null);
        if (entity.getDisableFlag() == null) {
            entity.setDisableFlag(0);
        }

        int rows = shipperInvoiceMapper.insert(entity);
        if (rows <= 0) {
            return JsonVO.fail("新增开票信息失败");
        }
        return JsonVO.success(entity.getInvoiceId());
    }

    /**
     * 实体转 VO
     */
    private InvoiceVO toInvoiceVO(ShipperInvoice entity) {
        InvoiceVO vo = new InvoiceVO();
        BeanUtils.copyProperties(entity, vo);
        return vo;
    }
}