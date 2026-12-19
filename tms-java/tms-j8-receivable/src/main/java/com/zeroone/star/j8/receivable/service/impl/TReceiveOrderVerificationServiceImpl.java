package com.zeroone.star.j8.receivable.service.impl;

import cn.hutool.core.bean.BeanUtil;
import cn.hutool.core.date.LocalDateTimeUtil;
import com.baomidou.mybatisplus.core.conditions.query.QueryWrapper;
import com.baomidou.mybatisplus.core.conditions.update.UpdateWrapper;
import com.zeroone.star.j8.receivable.entity.TOaBank;
import com.zeroone.star.j8.receivable.entity.TReceiveOrder;
import com.zeroone.star.j8.receivable.entity.TReceiveOrderVerification;
import com.zeroone.star.j8.receivable.exception.VerificationException;
import com.zeroone.star.j8.receivable.mapper.TOaBankMapper;
import com.zeroone.star.j8.receivable.mapper.TReceiveOrderMapper;
import com.zeroone.star.j8.receivable.mapper.TReceiveOrderVerificationMapper;
import com.zeroone.star.j8.receivable.service.ITReceiveOrderVerificationService;
import com.baomidou.mybatisplus.extension.service.impl.ServiceImpl;
import com.zeroone.star.project.components.excel.ExcelComponent;
import com.zeroone.star.project.components.fastdfs.FastDfsClientComponent;
import com.zeroone.star.project.components.user.UserHolder;
import com.zeroone.star.project.dto.FileDTO;
import com.zeroone.star.project.dto.j8.receivable.BatchVerificationDTO;
import com.zeroone.star.project.dto.j8.receivable.VerificationDTO;
import com.zeroone.star.project.dto.j8.receivable.VerificationVoidDTO;
import com.zeroone.star.project.query.j8.receivable.ReceiveOrderQuery;
import com.zeroone.star.project.vo.j8.receivable.VerificationExportVO;
import jakarta.annotation.Resource;
import jakarta.servlet.http.HttpServletResponse;
import org.springframework.http.MediaType;
import org.springframework.stereotype.Service;
import org.springframework.transaction.annotation.Transactional;

import java.beans.Transient;
import java.io.IOException;
import java.math.BigDecimal;
import java.net.URLEncoder;
import java.nio.charset.StandardCharsets;
import java.time.LocalDateTime;
import java.util.ArrayList;
import java.util.Collections;
import java.util.List;

/**
 * <p>
 * 收款单-核销记录 服务实现类
 * </p>
 *
 * @author saber
 * @since 2026-11-24
 */
@Service
public class TReceiveOrderVerificationServiceImpl extends ServiceImpl<TReceiveOrderVerificationMapper, TReceiveOrderVerification> implements ITReceiveOrderVerificationService {

    @Resource
    private TReceiveOrderMapper treceiveOrderMapper;
    @Resource
    private TReceiveOrderVerificationMapper treceiveOrderVerificationMapper;
    @Resource
    private TOaBankMapper tOaBankMapper;
    @Resource
    private UserHolder userHolder;
    @Resource
    private ExcelComponent excelComponent;

    private TReceiveOrderVerification transfer(VerificationDTO dto)
    {
        TReceiveOrderVerification entity=new TReceiveOrderVerification();
        entity=BeanUtil.copyProperties(dto,TReceiveOrderVerification.class,"verificationTime");
        TOaBank bank=tOaBankMapper.selectById(dto.getBankId());
        if(bank==null)throw new VerificationException("银行账户不存在");
        entity.setBankName(bank.getBankName());
        entity.setAccountName(bank.getAccountName());
        entity.setAccountNumber(bank.getAccountNumber());
        entity.setCreateTime(LocalDateTime.now());
        entity.setUpdateTime(LocalDateTime.now());
        entity.setCreateUserId(Long.valueOf(userHolder.getCurrentUser().getId()));
        entity.setCreateUserName(userHolder.getCurrentUser().getUsername());
        entity.setEnterpriseId(dto.getEnterpriseId());
        // 附件为文件对象数组，落库只取第一个文件的 url
        entity.setAttachment(FileDTO.firstUrl(dto.getAttachment()));
        entity.setVerificationTime(LocalDateTimeUtil.parse(dto.getVerificationTime(), "yyyy-MM-dd HH:mm:ss"));//付款时间
        return entity;
    }



    @Transactional(rollbackFor = Exception.class)
    @Override
    public void confirm(VerificationDTO dto) {
        Long receiveId=dto.getReceiveOrderId();
        TReceiveOrder tReceiveOrder = treceiveOrderMapper.selectById(receiveId);
        if(tReceiveOrder==null)throw new VerificationException("不存在这样的核销单!");
        // 前端不传收款公司时，取收款单所属企业兜底（企业隔离一致性）
        if(dto.getEnterpriseId()==null)dto.setEnterpriseId(tReceiveOrder.getEnterpriseId());
        Boolean makeInvoiceFlag = tReceiveOrder.getMakeInvoiceFlag();
        int checkStatus = tReceiveOrder.getCheckStatus();
        if(tReceiveOrder.getVerificationFlag()==1)throw new VerificationException("该账单已经核销");
        if(checkStatus==1)throw new VerificationException("该账单尚未核算");
        if(checkStatus==3||tReceiveOrder.getInvoiceStatus()==4)throw new VerificationException("该账单已作废");
        if(makeInvoiceFlag==null||makeInvoiceFlag&&tReceiveOrder.getInvoiceStatus()!=2)throw new VerificationException("该账单尚未开票");
        BigDecimal totalAmount = tReceiveOrder.getTotalAmount();//总金额
        BigDecimal alreadyAmount=treceiveOrderVerificationMapper.selectTotalVerificationAmount(dto.getReceiveOrderId());
        alreadyAmount=alreadyAmount.add(dto.getVerificationAmount());
        int result = totalAmount.compareTo(alreadyAmount);
        if(result <0)throw new VerificationException("核销金额不能大于待核销金额");
        else if(result==0)
        {
            tReceiveOrder.setVerificationFlag((byte) 1);
            tReceiveOrder.setUpdateTime(LocalDateTime.now());
            treceiveOrderMapper.updateById(tReceiveOrder);
        }
        TReceiveOrderVerification transferDo = transfer(dto);
        treceiveOrderVerificationMapper.insert(transferDo);
    }

    @Transactional(rollbackFor = Exception.class)
    @Override
    public void batchConfirm(VerificationDTO dto) {
        BigDecimal verificationAmount = dto.getVerificationAmount();
        Long receiveId=dto.getReceiveOrderId();
        TReceiveOrder order=treceiveOrderMapper.selectById(receiveId);
        BigDecimal alreadyAmount=treceiveOrderVerificationMapper.selectTotalVerificationAmount(receiveId);
        alreadyAmount=alreadyAmount.add(verificationAmount);
        if(!alreadyAmount.equals(order.getTotalAmount()))throw new VerificationException("批量核销的金额不能修改");
        confirm(dto);
    }

    @Transactional(rollbackFor = Exception.class)
    @Override
    public void voidVerification(VerificationVoidDTO dto) {
        TReceiveOrder tReceiveOrder = treceiveOrderMapper.selectById(dto.getReceiveOrderId());
        tReceiveOrder.setInvoiceStatus(4);
        tReceiveOrder.setCheckStatus(3);
        tReceiveOrder.setCheckRemark(dto.getReason());
        treceiveOrderMapper.updateById(tReceiveOrder);
    }

    @Override
    public void export(ReceiveOrderQuery query, HttpServletResponse response) {
        // 真实查询：与列表同一套筛选条件，不分页
        List<VerificationExportVO> list = treceiveOrderMapper.selectVerificationExport(query);
        if (list == null || list.isEmpty()) {
            // ExcelComponent 对空列表不创建 sheet，会生成损坏文件；补一条空记录保证表头
            list = Collections.singletonList(new VerificationExportVO());
        }
        try {
            String fileName = URLEncoder.encode("应收核销明细", StandardCharsets.UTF_8).replaceAll("\\+", "%20");
            response.setContentType("application/vnd.openxmlformats-officedocument.spreadsheetml.sheet");
            response.setCharacterEncoding(StandardCharsets.UTF_8.name());
            response.setHeader("Content-Disposition", "attachment;filename*=utf-8''" + fileName + ".xlsx");
            excelComponent.export("核销明细", response.getOutputStream(), VerificationExportVO.class, list);
        } catch (IOException e) {
            throw new RuntimeException("导出失败", e);
        }
    }
}
