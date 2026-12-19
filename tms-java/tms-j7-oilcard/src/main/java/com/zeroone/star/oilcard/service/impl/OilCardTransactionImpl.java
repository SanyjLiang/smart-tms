package com.zeroone.star.oilcard.service.impl;

import com.zeroone.star.oilcard.converter.MasterAssetMapper;
import com.zeroone.star.project.dto.j7.oil.oilm.UpdateConsumeAmountDTO;
import com.zeroone.star.project.dto.j7.oil.oilm.UpdateRechargeDTO;
import com.zeroone.star.oilcard.entity.OilCardBalanceRecordDO;
import com.zeroone.star.project.enums.ResultStatus;
import com.zeroone.star.oilcard.mapper.OilCardAssetMapper;
import com.zeroone.star.oilcard.service.OilCardTransaction;
import jakarta.annotation.Resource;
import org.springframework.stereotype.Service;
import org.springframework.transaction.support.TransactionTemplate;

import java.math.BigDecimal;

/**
 * <p>
 * 油卡资产服务
 * <p>
 * @author melon
 * @since 2026-11-24
 */

@Service
public class OilCardTransactionImpl implements OilCardTransaction {

    @Resource
    private OilCardAssetMapper oilCardAssetMapper;
    @Resource
    private MasterAssetMapper masterAssetMapper;
    @Resource
    private TransactionTemplate transactionTemplate;
    @Override
    public ResultStatus updateOilAssetConsumption(UpdateConsumeAmountDTO updateConsumeAmountDTO) {
        if(!checkMasterCard(updateConsumeAmountDTO.getOilCardId())){
            return ResultStatus.FAIL;
        }
        Boolean result = transactionTemplate.execute(status -> {
            try{
                OilCardBalanceRecordDO oilCardBalanceRecordDO = masterAssetMapper.toOilCardBalanceRecordDO(updateConsumeAmountDTO);
                BigDecimal beforeBalance=oilCardAssetMapper.getOilCardBalance(updateConsumeAmountDTO.getOilCardId());
                Long primaryKey = oilCardAssetMapper.getRecordPrimaryId();
                primaryKey = (primaryKey==null) ? 1L : primaryKey + 1;
                oilCardBalanceRecordDO.setBalanceRecordId(primaryKey);
                if(beforeBalance == null)return false;
                oilCardBalanceRecordDO.setBeforeBalance(beforeBalance);
                oilCardBalanceRecordDO.setChangeBalance(updateConsumeAmountDTO.getConsumedAmount());
                oilCardBalanceRecordDO.setAfterBalance(beforeBalance.subtract(updateConsumeAmountDTO.getConsumedAmount()));
                oilCardBalanceRecordDO.setTransactionTime(updateConsumeAmountDTO.getTransactionTime().toLocalDateTime());
                int effectRowBalance = oilCardAssetMapper.updateDecreaseBalance(updateConsumeAmountDTO.getOilCardId(), updateConsumeAmountDTO.getConsumedAmount());
                int effectRowRecord = oilCardAssetMapper.insertBalanceRecord(oilCardBalanceRecordDO);
                if(effectRowBalance==1&&effectRowRecord==1)
                    return true;
                status.setRollbackOnly();
                return false;
            }catch (Exception e){
                status.setRollbackOnly();
                return false;
            }
        });
        if(Boolean.FALSE.equals(result))return ResultStatus.FAIL;
        return ResultStatus.SUCCESS;
    }

    @Override
    public ResultStatus updateOilAssetGrowth(UpdateRechargeDTO updateRechargeDTO) {
        if(!checkMasterCard(updateRechargeDTO.getOilCardId())){
            return ResultStatus.FAIL;
        }
        Boolean result = transactionTemplate.execute(status -> {
            try{
                OilCardBalanceRecordDO oilCardBalanceRecordDO = masterAssetMapper.toOilCardBalanceRecordDO(updateRechargeDTO);
                BigDecimal beforeBalance=oilCardAssetMapper.getOilCardBalance(updateRechargeDTO.getOilCardId());
                Long primaryKey = oilCardAssetMapper.getRecordPrimaryId();
                primaryKey = (primaryKey==null) ? 1L : primaryKey + 1;
                oilCardBalanceRecordDO.setBalanceRecordId(primaryKey);
                if(beforeBalance == null)return false;
                oilCardBalanceRecordDO.setBeforeBalance(beforeBalance);
                oilCardBalanceRecordDO.setChangeBalance(updateRechargeDTO.getRechargeAmount());
                oilCardBalanceRecordDO.setAfterBalance(beforeBalance.add(updateRechargeDTO.getRechargeAmount()));
                oilCardBalanceRecordDO.setTransactionTime(updateRechargeDTO.getTransactionTime().toLocalDateTime());
                int effectRowBalance = oilCardAssetMapper.updateIncreaseBalance(updateRechargeDTO.getOilCardId(), updateRechargeDTO.getRechargeAmount());
                int effectRowRecord = oilCardAssetMapper.insertBalanceRecord(oilCardBalanceRecordDO);
                if(effectRowBalance==1&&effectRowRecord==1)
                    return true;
                status.setRollbackOnly();
                return false;
            }catch (Exception e){
                status.setRollbackOnly();
                return false;
            }
        });
        if(Boolean.FALSE.equals(result))return ResultStatus.FAIL;
        return ResultStatus.SUCCESS;
    }

    private boolean checkMasterCard(Long oilCardId){
        Long cardId=oilCardAssetMapper.checkCardExist(oilCardId);
        return cardId != null && cardId == 0L;
    }

}
