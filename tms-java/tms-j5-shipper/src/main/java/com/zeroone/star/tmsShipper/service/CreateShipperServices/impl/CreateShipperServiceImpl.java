package com.zeroone.star.tmsShipper.service.CreateShipperServices.impl;
import cn.hutool.core.bean.BeanUtil;
import com.baomidou.mybatisplus.core.toolkit.IdWorker;
import com.zeroone.star.project.components.fastdfs.FastDfsClientComponent;
import com.zeroone.star.project.components.fastdfs.FastDfsFileInfo;
import com.zeroone.star.project.dto.j5.shipper.zzh.*;
import com.zeroone.star.tmsShipper.entity.zzh.ZzhUserHolder;
import com.zeroone.star.tmsShipper.entity.zzh.MailAddress_zzh;
import com.zeroone.star.tmsShipper.entity.zzh.PaymentWay_zzh;
import com.zeroone.star.tmsShipper.entity.zzh.ShipperContact;
import com.zeroone.star.tmsShipper.entity.zzh.ShipperEnterprise;
import com.zeroone.star.tmsShipper.entity.zzh.ShipperInvoice;
import com.zeroone.star.tmsShipper.entity.zzh.ShipperType;
import com.zeroone.star.tmsShipper.entity.zzh.TShipper;
import com.zeroone.star.tmsShipper.mapper.zzhMapper.MailAddressMapper_zzh;
import com.zeroone.star.tmsShipper.mapper.zzhMapper.PaymentWayMapper_zzh;
import com.zeroone.star.tmsShipper.mapper.zzhMapper.TShipperMapper_zzh;
import com.zeroone.star.tmsShipper.mapper.zzhMapper.ShipperContactMapper_zzh;
import com.zeroone.star.tmsShipper.mapper.zzhMapper.ShipperEnterpriseMapper;
import com.zeroone.star.tmsShipper.mapper.zzhMapper.ShipperInvoiceMapper_zzh;
import com.zeroone.star.tmsShipper.mapper.zzhMapper.ShipperTypeMapper;
import com.zeroone.star.tmsShipper.service.CreateShipperServices.CreateShipperService;
import jakarta.annotation.Resource;
import lombok.RequiredArgsConstructor;
import org.springframework.beans.factory.annotation.Value;
import org.springframework.stereotype.Service;
import org.springframework.transaction.annotation.Transactional;
import org.springframework.util.StringUtils;
import org.springframework.web.multipart.MultipartFile;

import java.io.IOException;
import java.math.BigDecimal;
import java.util.List;
import java.util.stream.Collectors;
@Service
@RequiredArgsConstructor
public class CreateShipperServiceImpl implements CreateShipperService {

    private final TShipperMapper_zzh shipperMapper;
    private final ShipperContactMapper_zzh shipperContactMapperZzh;
    private final ShipperInvoiceMapper_zzh shipperInvoiceMapperZzh;
    private final PaymentWayMapper_zzh paymentWayMapper;
    private final MailAddressMapper_zzh mailAddressMapper;
    private final ShipperEnterpriseMapper shipperEnterpriseMapper;
    private final ShipperTypeMapper shipperTypeMapper;
    private final ZzhUserHolder zzhUserHolder;

    @Resource
    private FastDfsClientComponent fastDfsClientComponent;

    /** nginx 访问 FastDFS 的前缀，来自 Nacos third-services.yaml */
    @Value("${fastdfs.nginx-servers:}")
    private String nginxServers;

    @Override
    @Transactional(rollbackFor = Exception.class)
    public void addShipper(ShipperAddDTO dto, MultipartFile consignorImageFile, List<MultipartFile> attachmentFiles) {
        Long enterpriseId = zzhUserHolder.getEnterpriseId();
        String userId = zzhUserHolder.getUserId();
        String username = zzhUserHolder.getUsername();
        if (userId == null || username == null) {
            throw new IllegalStateException("当前登录用户信息不完整");
        }

        // 上传后把 URL 回填到 DTO，前端只管传文件、不用自己传 URL。
        if (consignorImageFile != null && !consignorImageFile.isEmpty()) {
            dto.setConsignorImage(upload(consignorImageFile));
        }
        if (attachmentFiles != null && !attachmentFiles.isEmpty()) {
            String urls = attachmentFiles.stream()
                    .filter(f -> f != null && !f.isEmpty())
                    .map(this::upload)
                    .collect(Collectors.joining(","));
            if (StringUtils.hasText(urls)) {
                dto.setAttachment(urls);
            }
        }

        TShipper shipper = new TShipper();
        BeanUtil.copyProperties(dto, shipper);
        shipper.setShipperId(IdWorker.getId());
        shipper.setEnterpriseId(enterpriseId);
        shipper.setMakeInvoiceFlag((byte) dto.getMake_invoice_flag());
        shipper.setTaxPoint(dto.getTaxPoint() == null ? new BigDecimal("9.00") : dto.getTaxPoint());
        shipper.setAccountPeriod(dto.getAccountPeriod());
        shipper.setShipperNature((byte) dto.getShipperNature());
        shipper.setTagType((byte) dto.getTagType());
        shipper.setGrade((byte) dto.getGrade());
        shipper.setDeductTaxFlag((byte) 0);
        shipper.setDeductTaxRatio(BigDecimal.ZERO);
        shipper.setVerifyFlag((byte) 0);
        shipper.setAuditStatus(1);
        shipper.setDisableFlag((byte) 0);
        shipper.setDeletedFlag((byte) 0);
        shipper.setCreateUserId(toLong(userId));
        shipper.setCreateUserName(username);
        shipperMapper.insert(shipper);

        saveEnterpriseRelation(shipper.getShipperId(), enterpriseId);
        saveShipperType(shipper.getShipperId(), dto.getShipperType());
        saveContacts(shipper.getShipperId(), dto.getContacts());
        saveInvoices(shipper.getShipperId(), dto.getInvoices());
        savePaymentWays(shipper.getShipperId(), dto.getBankAccounts());
        saveAddresses(shipper.getShipperId(), dto.getAddresses());
    }

    private void saveEnterpriseRelation(Long shipperId, Long enterpriseId) {
        ShipperEnterprise relation = new ShipperEnterprise();
        relation.setShipperId(shipperId);
        relation.setEnterpriseId(enterpriseId);
        shipperEnterpriseMapper.insert(relation);
    }

    private void saveShipperType(Long shipperId, Integer shipperType) {
        if (shipperType == null) {
            return;
        }
        ShipperType shipperTypeRecord = new ShipperType();
        shipperTypeRecord.setShipperId(shipperId);
        shipperTypeRecord.setShipperType(shipperType);
        shipperTypeMapper.insert(shipperTypeRecord);
    }

    private void saveContacts(Long shipperId, List<ContactAddDTO> contacts) {
        if (contacts == null || contacts.isEmpty()) {
            return;
        }
        for (ContactAddDTO dto : contacts) {
            ShipperContact contact = new ShipperContact();
            contact.setShipperId(shipperId);
            contact.setContactName(dto.getContactName());
            contact.setContactPhone(dto.getContactPhone());
            contact.setPosition(dto.getPosition());
            contact.setRemark(dto.getRemark());
            contact.setDefaultFlag(0);
            contact.setDeletedFlag(0);
            shipperContactMapperZzh.insert(contact);
        }
    }

    private void saveInvoices(Long shipperId, List<NewInvoiceAddDTO> invoices) {
        if (invoices == null) {
            return;
        }
        for (NewInvoiceAddDTO dto : invoices) {
            ShipperInvoice invoice = new ShipperInvoice();
            invoice.setShipperId(shipperId);
            invoice.setInvoiceNo(dto.getInvoiceNo());
            invoice.setInvoiceName(dto.getInvoiceName());
            invoice.setInvoicePhone(dto.getInvoicePhone());
            invoice.setInvoiceBankName(dto.getInvoiceBankName());
            invoice.setInvoiceBankAccount(dto.getInvoiceBankAccount());
            invoice.setInvoiceBankNo(dto.getInvoiceBankNo());
            invoice.setInvoiceBankAddress(dto.getInvoiceBankAddress());
            invoice.setLoanCardNo(dto.getLoanCardNo());
            invoice.setInvoiceAddress(dto.getInvoiceAddress());
            invoice.setAttachment(dto.getAttachment());
            invoice.setDisableFlag(dto.getDisableFlag());
            invoice.setDeletedFlag(0);
            shipperInvoiceMapperZzh.insert(invoice);
        }
    }

    private void savePaymentWays(Long shipperId, List<BankNewsAddDTO> bankAccounts) {
        if (bankAccounts == null) {
            return;
        }
        for (BankNewsAddDTO dto : bankAccounts) {
            PaymentWay_zzh paymentWay = new PaymentWay_zzh();
            paymentWay.setPaymentWayId(IdWorker.getId());
            paymentWay.setShipperId(shipperId);
            paymentWay.setPaymentType(toInteger(dto.getPaymentType()));
            paymentWay.setAccountName(dto.getInvoiceBankName());
            paymentWay.setAccountNumber(dto.getInvoiceBankAccount());
            paymentWay.setBankName(dto.getBankName());
            paymentWay.setBankBranchName(dto.getBankBranchName());
            paymentWay.setReceiveImage(dto.getReceiveImage());
            paymentWay.setPublicAccountFlag(toInteger(dto.getPublicAccountFlag()));
            paymentWay.setAttachment(dto.getAttachment());
            paymentWay.setDefaultFlag(0);
            paymentWay.setDeletedFlag(0);
            paymentWayMapper.insert(paymentWay);
        }
    }

    private void saveAddresses(Long shipperId, List<NewAddressAddDTO> addresses) {
        if (addresses == null) {
            return;
        }
        for (NewAddressAddDTO dto : addresses) {
            MailAddress_zzh address = new MailAddress_zzh();
            address.setMailAddressId(IdWorker.getId());
            address.setShipperId(shipperId);
            address.setReceivePerson(dto.getReceivePerson());
            address.setReceivePersonPhone(dto.getReceivePersonPhone());
            address.setReceiveProvinceName(dto.getReceiveProvinceName());
            address.setReceiveCityName(dto.getReceiveCityName());
            address.setReceiveDistrictName(dto.getReceiveDistrictName());
            address.setReceiveAddress(dto.getReceiveAddress());
            address.setDefaultFlag(toInteger(dto.getDefaultFlag()));
            address.setDeletedFlag(0);
            mailAddressMapper.insert(address);
        }
    }

    /**
     * 用 FastDFS 组件上传文件，返回 nginx 可访问 URL。
     */
    private String upload(MultipartFile file) {
        if (file == null || file.isEmpty()) {
            throw new IllegalArgumentException("上传文件不能为空");
        }
        String extName = null;
        String original = file.getOriginalFilename();
        if (StringUtils.hasText(original) && original.contains(".")) {
            extName = original.substring(original.lastIndexOf('.') + 1);
        }
        try {
            FastDfsFileInfo info = fastDfsClientComponent.uploadFile(file.getBytes(), extName);
            if (info == null) {
                throw new IllegalStateException("FastDFS 上传失败，未返回文件信息");
            }
            if (!StringUtils.hasText(nginxServers)) {
                throw new IllegalStateException("未配置 fastdfs.nginx-servers");
            }
            String prefix = nginxServers.startsWith("http") ? nginxServers : "http://" + nginxServers;
            if (!prefix.endsWith("/")) {
                prefix += "/";
            }
            String url = fastDfsClientComponent.fetchUrl(info, prefix, false);
            if (!StringUtils.hasText(url)) {
                throw new IllegalStateException("获取文件上传地址失败");
            }
            return url;
        } catch (IOException e) {
            throw new IllegalStateException("读取上传文件失败", e);
        } catch (Exception e) {
            if (e instanceof IllegalStateException) {
                throw (IllegalStateException) e;
            }
            throw new IllegalStateException("FastDFS 上传异常", e);
        }
    }

    private Integer toInteger(String value) {
        return StringUtils.hasText(value) ? Integer.valueOf(value.trim()) : null;
    }

    private Long toLong(String value) {
        return StringUtils.hasText(value) ? Long.valueOf(value.trim()) : null;
    }
}
